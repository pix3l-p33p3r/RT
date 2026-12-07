/* OpenCL 1.2 multi-GPU ray tracer (sp/pl/cy/cn + shadows + Phong + jitter). */

#define V3(a) ((float3)((a)[0], (a)[1], (a)[2]))

typedef struct {
	int		type;
	float	pos[3];
	float	axis[3];
	float	v2[3];
	float	color[3];
	float	radius;
	float	height;
	float	shininess;
	float	reflectivity;
	float	mirror;
	float	transp;
	float	ior;
	int		pattern;
	float	bump;
	int		is_neg;
	int		tex_off;
	int		tex_w;
	int		tex_h;
} GpuObj;

typedef struct {
	float	pos[3];
	float	color[3];
	float	intensity;
	int		is_dir;
	float	radius;
} GpuLight;

typedef struct {
	float	origin[3];
	float	center[3];
	float	u[3];
	float	v[3];
	float	cam_u[3];
	float	horizontal;
	float	aspect;
	int		stereo_mode;
} GpuCam;

static uint	pcg_hash(uint v)
{
	uint	state;
	uint	word;

	state = v * 747796405u + 2891336453u;
	word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
	return ((word >> 22u) ^ word);
}

static float	rand_u(uint *seed)
{
	*seed = pcg_hash(*seed);
	return ((float)(*seed) * (1.0f / 4294967295.0f));
}

static float	dot3(float3 a, float3 b)
{
	return (a.x * b.x + a.y * b.y + a.z * b.z);
}

static float3	norm3(float3 a)
{
	float	l;

	l = sqrt(dot3(a, a));
	if (l < 1e-8f)
		return (a);
	return (a / l);
}

static int	hit_sphere(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos;
	float3	oc;
	float	b;
	float	c;
	float	disc;
	float	t0;

	pos = V3(o.pos);
	oc = ro - pos;
	b = 2.0f * dot3(oc, rd);
	c = dot3(oc, oc) - o.radius * o.radius;
	disc = b * b - 4.0f * c;
	if (disc < 0.0f)
		return (0);
	t0 = (-b - sqrt(disc)) * 0.5f;
	if (t0 < 1e-3f)
		t0 = (-b + sqrt(disc)) * 0.5f;
	if (t0 < 1e-3f)
		return (0);
	*t = t0;
	*n = norm3((ro + rd * t0) - pos);
	return (1);
}

static int	hit_plane(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	axis;
	float	denom;
	float	d;
	float	tt;

	axis = norm3(V3(o.axis));
	denom = dot3(axis, rd);
	if (fabs(denom) < 1e-6f)
		return (0);
	d = -dot3(axis, V3(o.pos));
	tt = (-d - dot3(ro, axis)) / denom;
	if (tt < 1e-3f)
		return (0);
	*t = tt;
	*n = axis;
	if (dot3(*n, rd) > 0.0f)
		*n = -*n;
	return (1);
}

static int	hit_cylinder(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos;
	float3	ca;
	float3	oc;
	float	card;
	float	caoc;
	float	a;
	float	b;
	float	c;
	float	disc;
	float	s;
	float	roots[2];
	float	best;
	float3	best_n;
	int		found;
	int		k;

	pos = V3(o.pos);
	ca = norm3(V3(o.axis));
	oc = ro - pos;
	card = dot3(ca, rd);
	caoc = dot3(ca, oc);
	best = 1e30f;
	found = 0;
	a = dot3(rd, rd) - card * card;
	b = 2.0f * (dot3(rd, oc) - card * caoc);
	c = dot3(oc, oc) - caoc * caoc - o.radius * o.radius;
	disc = b * b - 4.0f * a * c;
	if (disc >= 0.0f && fabs(a) > 1e-8f)
	{
		s = sqrt(disc);
		roots[0] = (-b - s) / (2.0f * a);
		roots[1] = (-b + s) / (2.0f * a);
		for (k = 0; k < 2; k++)
		{
			if (roots[k] > 1e-3f && roots[k] < best)
			{
				float3 p = ro + rd * roots[k];
				float h = dot3(p - pos, ca);
				if (fabs(h) <= o.height)
				{
					best = roots[k];
					best_n = norm3(p - pos - ca * h);
					found = 1;
				}
			}
		}
	}
	if (fabs(card) > 1e-6f)
	{
		float cap_h[2] = { o.height, -o.height };
		for (k = 0; k < 2; k++)
		{
			float3 cc = pos + ca * cap_h[k];
			float tc = dot3(cc - ro, ca) / card;
			if (tc > 1e-3f && tc < best)
			{
				float3 p = ro + rd * tc;
				float3 d = p - cc;
				if (dot3(d, d) <= o.radius * o.radius)
				{
					best = tc;
					best_n = (cap_h[k] > 0.0f) ? ca : -ca;
					found = 1;
				}
			}
		}
	}
	if (!found)
		return (0);
	*t = best;
	*n = best_n;
	return (1);
}

static int	hit_cone(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos;
	float3	ca;
	float3	oc;
	float	ratio;
	float	k2;
	float	card;
	float	caoc;
	float	a;
	float	b;
	float	c;
	float	disc;
	float	s;
	float	roots[2];
	float	best;
	float3	best_n;
	int		found;
	int		k;

	pos = V3(o.pos);
	ca = norm3(V3(o.axis));
	oc = ro - pos;
	ratio = o.radius / fmax(o.height, 1e-4f);
	k2 = ratio * ratio;
	card = dot3(ca, rd);
	caoc = dot3(ca, oc);
	best = 1e30f;
	found = 0;
	a = dot3(rd, rd) - (1.0f + k2) * card * card;
	b = 2.0f * (dot3(rd, oc) - (1.0f + k2) * card * caoc);
	c = dot3(oc, oc) - (1.0f + k2) * caoc * caoc;
	disc = b * b - 4.0f * a * c;
	if (disc >= 0.0f && fabs(a) > 1e-8f)
	{
		s = sqrt(disc);
		roots[0] = (-b - s) / (2.0f * a);
		roots[1] = (-b + s) / (2.0f * a);
		for (k = 0; k < 2; k++)
		{
			if (roots[k] > 1e-3f && roots[k] < best)
			{
				float3 p = ro + rd * roots[k];
				float h = dot3(p - pos, ca);
				if (fabs(h) <= o.height)
				{
					best = roots[k];
					best_n = norm3(p - pos - ca * h * (1.0f + k2));
					found = 1;
				}
			}
		}
	}
	if (fabs(card) > 1e-6f)
	{
		float cap_h[2] = { o.height, -o.height };
		for (k = 0; k < 2; k++)
		{
			float3 cc = pos + ca * cap_h[k];
			float tc = dot3(cc - ro, ca) / card;
			if (tc > 1e-3f && tc < best)
			{
				float3 p = ro + rd * tc;
				float3 d = p - cc;
				if (dot3(d, d) <= o.radius * o.radius)
				{
					best = tc;
					best_n = (cap_h[k] > 0.0f) ? ca : -ca;
					found = 1;
				}
			}
		}
	}
	if (!found)
		return (0);
	*t = best;
	*n = best_n;
	return (1);
}

static float3	glass_tint3(float3 base_c)
{
	return ((float3)(0.35f + 0.65f * base_c.x,
			0.35f + 0.65f * base_c.y,
			0.35f + 0.65f * base_c.z));
}

static int	hit_triangle(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	v0 = V3(o.pos);
	float3	v1 = V3(o.axis);
	float3	v2 = V3(o.v2);
	float3	e1 = v1 - v0;
	float3	e2 = v2 - v0;
	float3	h = cross(rd, e2);
	float	a = dot3(e1, h);
	if (fabs(a) < 1e-6f)
		return (0);
	float	f = 1.0f / a;
	float3	s = ro - v0;
	float	u = f * dot3(s, h);
	if (u < 0.0f || u > 1.0f)
		return (0);
	float3	q = cross(s, e1);
	float	v = f * dot3(rd, q);
	if (v < 0.0f || u + v > 1.0f)
		return (0);
	float	tt = f * dot3(e2, q);
	if (tt < 1e-3f)
		return (0);
	*t = tt;
	*n = norm3(cross(e1, e2));
	if (dot3(*n, rd) > 0.0f)
		*n = -*n;
	return (1);
}

static int	hit_half_sphere(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos = V3(o.pos);
	float3	axis = norm3(V3(o.axis));
	float3	oc = ro - pos;
	float	b = 2.0f * dot3(oc, rd);
	float	c = dot3(oc, oc) - o.radius * o.radius;
	float	disc = b * b - 4.0f * c;
	if (disc < 0.0f)
		return (0);
	float	sd = sqrt(disc);
	float	roots[2] = { (-b - sd) * 0.5f, (-b + sd) * 0.5f };
	for (int k = 0; k < 2; k++)
	{
		if (roots[k] > 1e-3f)
		{
			float3 p = ro + rd * roots[k];
			if (dot3(p - pos, axis) >= -1e-4f)
			{
				*t = roots[k];
				*n = norm3(p - pos);
				return (1);
			}
		}
	}
	return (0);
}

static int	hit_disk(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos = V3(o.pos);
	float3	axis = norm3(V3(o.axis));
	float	denom = dot3(axis, rd);
	if (fabs(denom) < 1e-6f)
		return (0);
	float	tt = dot3(pos - ro, axis) / denom;
	if (tt < 1e-3f)
		return (0);
	float3	p = ro + rd * tt;
	float3	d = p - pos;
	if (dot3(d, d) > o.radius * o.radius)
		return (0);
	*t = tt;
	*n = (denom > 0.0f) ? -axis : axis;
	return (1);
}

static int	hit_paraboloid(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos = V3(o.pos);
	float3	ax = norm3(V3(o.axis));
	float3	ref = (fabs(ax.z) < 0.9f) ? (float3)(0, 0, 1) : (float3)(1, 0, 0);
	float3	u = norm3(cross(ref, ax));
	float3	v = cross(ax, u);
	float	inv_r = 1.0f / fmax(o.radius, 1e-4f);
	float	inv_h = 1.0f / fmax(o.height, 1e-4f);
	float3	oc = ro - pos;
	float3	lo = (float3)(dot3(oc, u) * inv_r, dot3(oc, v) * inv_r,
			dot3(oc, ax) * inv_h);
	float3	ld = (float3)(dot3(rd, u) * inv_r, dot3(rd, v) * inv_r,
			dot3(rd, ax) * inv_h);
	float	a = ld.x * ld.x + ld.y * ld.y;
	float	b = 2.0f * (lo.x * ld.x + lo.y * ld.y) - ld.z;
	float	c = lo.x * lo.x + lo.y * lo.y - lo.z;
	float	best = 1e30f;
	float3	bp = (float3)(0, 0, 0);
	int		found = 0;
	if (fabs(a) < 1e-6f)
	{
		if (fabs(b) > 1e-6f)
		{
			float r0 = -c / b;
			float3 lp = lo + ld * r0;
			if (r0 > 1e-3f && lp.z >= 0.0f && lp.z <= 1.0f)
			{
				best = r0;
				bp = lp;
				found = 1;
			}
		}
	}
	else
	{
		float disc = b * b - 4.0f * a * c;
		if (disc >= 0.0f)
		{
			float sd = sqrt(disc);
			float rts[2] = { (-b - sd) / (2.0f * a), (-b + sd) / (2.0f * a) };
			for (int k = 0; k < 2; k++)
			{
				if (rts[k] > 1e-3f && rts[k] < best)
				{
					float3 lp = lo + ld * rts[k];
					if (lp.z >= 0.0f && lp.z <= 1.0f)
					{
						best = rts[k];
						bp = lp;
						found = 1;
					}
				}
			}
		}
	}
	if (!found)
		return (0);
	*t = best;
	float3 wn = u * (2.0f * bp.x * inv_r) + v * (2.0f * bp.y * inv_r)
		- ax * inv_h;
	*n = norm3(wn);
	if (dot3(*n, rd) > 0.0f)
		*n = -*n;
	return (1);
}

static int	hit_torus(float3 ro, float3 rd, GpuObj o, float *t, float3 *n)
{
	float3	pos = V3(o.pos);
	float3	ax = norm3(V3(o.axis));
	float3	ref = (fabs(ax.z) < 0.9f) ? (float3)(0, 0, 1) : (float3)(1, 0, 0);
	float3	u = norm3(cross(ref, ax));
	float3	v = cross(ax, u);
	float3	oc = ro - pos;
	float3	lo = (float3)(dot3(oc, u), dot3(oc, v), dot3(oc, ax));
	float3	ld = norm3((float3)(dot3(rd, u), dot3(rd, v), dot3(rd, ax)));
	float	rb = o.radius + o.height + 0.02f;
	float	b = 2.0f * dot3(lo, ld);
	float	c = dot3(lo, lo) - rb * rb;
	float	disc = b * b - 4.0f * c;
	if (disc < 0.0f)
		return (0);
	float	sd = sqrt(disc);
	float	t0 = fmax((-b - sd) * 0.5f, 1e-3f);
	float	t1 = (-b + sd) * 0.5f;
	if (t1 < 1e-3f)
		return (0);
	float	tt = t0;
	for (int s = 0; s < 48 && tt <= t1; s++)
	{
		float3 p = lo + ld * tt;
		float q = sqrt(p.x * p.x + p.y * p.y) - o.radius;
		float d = sqrt(q * q + p.z * p.z) - o.height;
		if (fabs(d) < 1e-3f)
		{
			float qlen = fmax(sqrt(p.x * p.x + p.y * p.y), 1e-6f);
			float fac = 1.0f - o.radius / qlen;
			float3 wn = norm3(u * (p.x * fac) + v * (p.y * fac) + ax * p.z);
			if (dot3(wn, rd) > 0.0f)
				wn = -wn;
			*t = tt;
			*n = wn;
			return (1);
		}
		tt += fmax(fabs(d), 1e-3f);
	}
	return (0);
}

static int	gpu_point_in_neg(float3 p, __global const GpuObj *objs, int nobj)
{
	for (int i = 0; i < nobj; i++)
	{
		if (!objs[i].is_neg)
			continue ;
		float3 d = p - V3(objs[i].pos);
		if (dot3(d, d) < objs[i].radius * objs[i].radius)
			return (i);
	}
	return (-1);
}

static float3	gpu_surface_color(float3 p, GpuObj o)
{
	float3	base_c = V3(o.color);
	float	u;
	float	v;

	if (o.pattern == 0 || o.pattern >= 4)
		return (base_c);
	if (o.type == 1 || o.type == 6)
	{
		float3 d = norm3(p - V3(o.pos));
		u = 0.5f + atan2(d.y, d.x) / (2.0f * 3.14159265f);
		v = 0.5f - asin(clamp(d.z, -1.0f, 1.0f)) / 3.14159265f;
	}
	else
	{
		u = p.x * 0.4f;
		v = p.y * 0.4f;
	}
	if (o.pattern == 1)
	{
		int iu = (int)floor(u * 4.0f);
		int iv = (int)floor(v * 4.0f);
		return (((iu + iv) & 1) ? base_c : base_c * 0.18f);
	}
	if (o.pattern == 2)
	{
		float s = 0.5f + 0.5f * sin((u * 12.0f + sin(v * 6.0f)) * 3.14159f);
		return (base_c * (0.35f + 0.65f * s));
	}
	float m = 0.5f + 0.5f * sin((p.x * 2.5f + sin(p.y * 3.0f + p.z * 2.0f) * 2.2f));
	return (base_c * (0.3f + 0.7f * m));
}

static float3	gpu_apply_bump(float3 p, float3 n, float bump)
{
	if (bump <= 0.0f)
		return (n);
	float3	ref = (fabs(n.z) < 0.9f) ? (float3)(0, 0, 1) : (float3)(1, 0, 0);
	float3	t1 = norm3(cross(ref, n));
	float3	t2 = cross(n, t1);
	float	du = sin(p.x * 14.0f + p.z * 7.0f) * bump;
	float	dv = cos(p.y * 14.0f + p.x * 7.0f) * bump;
	return (norm3(n + t1 * du + t2 * dv));
}

static float3	tex_fetch(__global const uchar *t, GpuObj o, int x, int y)
{
	x = ((x % o.tex_w) + o.tex_w) % o.tex_w;
	y = clamp(y, 0, o.tex_h - 1);
	int i = o.tex_off + (y * o.tex_w + x) * 3;
	return ((float3)((float)t[i], (float)t[i + 1], (float)t[i + 2])
		* (1.0f / 255.0f));
}

/* Same UV mapping and bilinear filter as the CPU path (Material/surface.c). */
static float3	sample_tex(__global const uchar *t, GpuObj o, float3 p)
{
	float	u;
	float	v;

	if (o.type == 1 || o.type == 6)
	{
		float3 d = norm3(p - V3(o.pos));
		u = 0.5f + atan2(d.y, d.x) / (2.0f * 3.14159265f);
		v = 0.5f + asin(clamp(d.z, -1.0f, 1.0f)) / 3.14159265f;
	}
	else
	{
		u = p.x * 0.125f;
		v = p.y * 0.125f;
	}
	float fx = (u - floor(u)) * (float)o.tex_w - 0.5f;
	float fy = (v - floor(v)) * (float)o.tex_h - 0.5f;
	int x = (int)floor(fx);
	int y = (int)floor(fy);
	fx -= (float)x;
	fy -= (float)y;
	float3 top = mix(tex_fetch(t, o, x, y), tex_fetch(t, o, x + 1, y), fx);
	float3 bot = mix(tex_fetch(t, o, x, y + 1),
			tex_fetch(t, o, x + 1, y + 1), fx);
	return (mix(top, bot, fy));
}

static int	intersect(float3 ro, float3 rd, __global const GpuObj *objs,
		int nobj, float *tmin, float3 *n, float3 *col,
		float *shininess, float *reflectivity, float *mirror,
		float *transp, float *ior, int *oid)
{
	int		i;
	float	t;
	float3	nn;
	int		hit;

	*tmin = 1e30f;
	*oid = -1;
	*mirror = 0.0f;
	*transp = 0.0f;
	*ior = 1.0f;
	hit = 0;
	for (i = 0; i < nobj; i++)
	{
		GpuObj o = objs[i];
		if (o.is_neg)
			continue ;
		t = 1e30f;
		if (o.type == 1 && hit_sphere(ro, rd, o, &t, &nn))
			;
		else if (o.type == 2 && hit_plane(ro, rd, o, &t, &nn))
			;
		else if (o.type == 3 && hit_cylinder(ro, rd, o, &t, &nn))
			;
		else if (o.type == 4 && hit_cone(ro, rd, o, &t, &nn))
			;
		else if (o.type == 5 && hit_triangle(ro, rd, o, &t, &nn))
			;
		else if (o.type == 6 && hit_half_sphere(ro, rd, o, &t, &nn))
			;
		else if (o.type == 7 && hit_disk(ro, rd, o, &t, &nn))
			;
		else if (o.type == 8 && hit_paraboloid(ro, rd, o, &t, &nn))
			;
		else if (o.type == 9 && hit_torus(ro, rd, o, &t, &nn))
			;
		else
			continue ;
		if (t < *tmin)
		{
			float3 hp = ro + rd * t;
			*tmin = t;
			*n = gpu_apply_bump(hp, nn, o.bump);
			*col = gpu_surface_color(hp, o);
			*shininess = o.shininess;
			*reflectivity = o.reflectivity;
			*mirror = o.mirror;
			*transp = o.transp;
			*ior = o.ior;
			*oid = i;
			hit = 1;
		}
	}
	if (hit)
	{
		int nidx = gpu_point_in_neg(ro + rd * (*tmin), objs, nobj);
		if (nidx >= 0)
		{
			GpuObj neg = objs[nidx];
			float3 oc = ro - V3(neg.pos);
			float b = 2.0f * dot3(oc, rd);
			float c = dot3(oc, oc) - neg.radius * neg.radius;
			float disc = b * b - 4.0f * c;
			if (disc >= 0.0f)
			{
				float tex = (-b + sqrt(disc)) * 0.5f;
				float3 ep = ro + rd * tex;
				GpuObj host = objs[*oid];
				float3 hd = ep - V3(host.pos);
				if (host.type == 1 && dot3(hd, hd) < host.radius * host.radius)
				{
					*tmin = tex;
					*n = norm3(V3(neg.pos) - ep);
					return (1);
				}
			}
			return (0);
		}
	}
	return (hit);
}

static float3	gpu_shadow_atten(float3 p, float3 ldir, float ldist,
		__global const GpuObj *objs, int nobj, int self_id)
{
	float3	atten = (float3)(1.0f, 1.0f, 1.0f);
	float3	ro = p + ldir * 1e-3f;

	for (int i = 0; i < nobj; i++)
	{
		if (i == self_id || objs[i].is_neg || objs[i].pattern >= 5)
			continue ;
		GpuObj o = objs[i];
		float t = 1e30f;
		float3 nn;
		int h = 0;
		if (o.type == 1)
			h = hit_sphere(ro, ldir, o, &t, &nn);
		else if (o.type == 2)
			h = hit_plane(ro, ldir, o, &t, &nn);
		else if (o.type == 3)
			h = hit_cylinder(ro, ldir, o, &t, &nn);
		else if (o.type == 4)
			h = hit_cone(ro, ldir, o, &t, &nn);
		else if (o.type == 5)
			h = hit_triangle(ro, ldir, o, &t, &nn);
		else if (o.type == 6)
			h = hit_half_sphere(ro, ldir, o, &t, &nn);
		else if (o.type == 7)
			h = hit_disk(ro, ldir, o, &t, &nn);
		else if (o.type == 8)
			h = hit_paraboloid(ro, ldir, o, &t, &nn);
		else if (o.type == 9)
			h = hit_torus(ro, ldir, o, &t, &nn);
		if (!h || t >= ldist || gpu_point_in_neg(ro + ldir * t, objs, nobj) >= 0)
			continue ;
		if (o.transp <= 0.0f)
			return ((float3)(0.0f, 0.0f, 0.0f));
		atten *= glass_tint3(V3(o.color)) * o.transp;
	}
	return (atten);
}

static float3	shade_direct(float3 p, float3 n, float3 rd, float3 col,
		float shininess, float reflectivity, int oid,
		__global const GpuObj *objs, int nobj,
		__global const GpuLight *lights, int nlight, float3 ambient, uint *seed)
{
	float3	lit = ambient;

	for (int li = 0; li < nlight; li++)
	{
		float3 lcol = V3(lights[li].color);
		float3 ldir;
		float ldist;
		if (lights[li].is_dir)
		{
			ldir = norm3(V3(lights[li].pos));
			ldist = 1e30f;
		}
		else
		{
			float3 lpos = V3(lights[li].pos);
			if (lights[li].radius > 0.0f)
			{
				float3 jv = (float3)(rand_u(seed) * 2.0f - 1.0f,
						rand_u(seed) * 2.0f - 1.0f,
						rand_u(seed) * 2.0f - 1.0f);
				lpos += norm3(jv) * (lights[li].radius * rand_u(seed));
			}
			ldir = lpos - p;
			ldist = sqrt(dot3(ldir, ldir));
			ldir = ldir / fmax(ldist, 1e-6f);
		}
		float3 atten = gpu_shadow_atten(p, ldir, ldist, objs, nobj, oid);
		if (atten.x <= 0.0f && atten.y <= 0.0f && atten.z <= 0.0f)
			continue ;
		float ndl = fmax(dot3(n, ldir), 0.0f);
		float diff = ndl * lights[li].intensity;
		if (diff > 0.0f)
			lit += col * lcol * atten * diff;
		if (shininess > 0.0f)
		{
			float3 r = ldir - n * (2.0f * dot3(ldir, n));
			float prod = dot3(norm3(r), rd);
			if (prod > 0.0f)
			{
				float spec = reflectivity * pow(prod, shininess)
					* lights[li].intensity;
				lit += lcol * atten * spec;
			}
		}
	}
	return (lit);
}

static float3	trace_one_ray(float3 ro, float3 rd, __global const GpuObj *objs,
		int nobj, __global const GpuLight *lights, int nlight,
		float3 ambient, uint *seed, __global const uchar *tex)
{
	float3	rgb = (float3)(0.0f, 0.0f, 0.0f);
	float3	wmask = (float3)(1.0f, 1.0f, 1.0f);
	float	tmin;
	float3	n;
	float3	col;
	float	shininess;
	float	reflectivity;
	float	mirror;
	float	transp;
	float	ior;
	int		oid;

	for (int bounce = 0; bounce <= 5; bounce++)
	{
		if (wmask.x + wmask.y + wmask.z < 1e-3f)
			break ;
		if (!intersect(ro, rd, objs, nobj, &tmin, &n, &col,
				&shininess, &reflectivity, &mirror, &transp, &ior, &oid))
			break ;
		float3 p = ro + rd * tmin;
		if (objs[oid].tex_w > 0)
			col = sample_tex(tex, objs[oid], p);
		float3 lit = col;
		if (objs[oid].pattern != 5)
			lit = shade_direct(p, n, rd, col, shininess, reflectivity, oid,
					objs, nobj, lights, nlight, ambient, seed);
		if ((mirror <= 0.0f && transp <= 0.0f) || bounce == 5)
		{
			rgb += lit * wmask;
			break ;
		}
		float opaque = fmax(0.0f, 1.0f - mirror - transp);
		rgb += lit * (wmask * opaque);
		float3 nn = (dot3(rd, n) > 0.0f) ? -n : n;
		if (transp > 0.0f)
		{
			if (mirror > 0.0f)
			{
				float3 rdir = norm3(rd - nn * (2.0f * dot3(rd, nn)));
				float3 rorg = p + nn * 1e-3f;
				float rt;
				float3 rn, rc;
				float rsh, rrf, rmr, rtr, rior;
				int roid;
				if (intersect(rorg, rdir, objs, nobj, &rt, &rn, &rc,
						&rsh, &rrf, &rmr, &rtr, &rior, &roid))
				{
					if (objs[roid].tex_w > 0)
						rc = sample_tex(tex, objs[roid], rorg + rdir * rt);
					float3 rlit = shade_direct(rorg + rdir * rt, rn, rdir, rc,
							rsh, rrf, roid, objs, nobj, lights, nlight,
							ambient, seed);
					rgb += rlit * (wmask * mirror);
				}
			}
			float cosi = dot3(rd, n);
			float eta = 1.0f / fmax(ior, 1.0f);
			if (cosi < 0.0f)
				cosi = -cosi;
			else
				eta = fmax(ior, 1.0f);
			float kt = 1.0f - eta * eta * (1.0f - cosi * cosi);
			wmask *= glass_tint3(col) * transp;
			if (kt < 0.0f)
			{
				ro = p + nn * 1e-3f;
				rd = norm3(rd - nn * (2.0f * dot3(rd, nn)));
			}
			else
			{
				ro = p - nn * 1e-3f;
				rd = norm3(rd * eta + nn * (eta * cosi - sqrt(kt)));
			}
		}
		else
		{
			wmask *= mirror;
			ro = p + nn * 1e-3f;
			rd = norm3(rd - nn * (2.0f * dot3(rd, nn)));
		}
	}
	return (rgb);
}

static void	make_eye_ray(__global const GpuCam *cam, float nx, float ny,
		float eye_sign, float3 *ro, float3 *rd)
{
	float3	orig = V3(cam->origin);
	float3	base_d = norm3(V3(cam->center) + V3(cam->u) * nx
			+ V3(cam->v) * ny - orig);
	float3	focal = orig + base_d * 8.0f;

	*ro = orig + V3(cam->cam_u) * (eye_sign * 0.18f);
	*rd = norm3(focal - *ro);
}

__kernel void	trace_frame(__global float *out,
		__global const GpuCam *cam,
		__global const GpuObj *objs,
		int nobj,
		__global const GpuLight *lights,
		int nlight,
		float3 ambient,
		int width,
		int height,
		int y_start,
		int y_count,
		int frame,
		__global const uchar *tex)
{
	int		id;
	int		x;
	int		ly;
	int		y;
	uint	seed;
	float	xoff;
	float	yoff;
	float	nx;
	float	ny;
	float3	ro;
	float3	rd;
	float3	rgb;

	id = (int)get_global_id(0);
	if (id >= width * y_count)
		return ;
	x = id % width;
	ly = id / width;
	y = y_start + ly;
	seed = (uint)(y * width + x) ^ ((uint)frame * 2654435761u);
	xoff = rand_u(&seed) - 0.5f;
	yoff = rand_u(&seed) - 0.5f;
	nx = (((float)x + xoff) * (2.0f / (float)width)) - 1.0f;
	ny = (((float)y + yoff) * (2.0f / (float)height)) - 1.0f;
	int		passes = (cam->stereo_mode == 1) ? 2 : 1;
	rgb = (float3)(0.0f, 0.0f, 0.0f);
	for (int pass = 0; pass < passes; pass++)
	{
		if (cam->stereo_mode == 1)
			make_eye_ray(cam, nx, ny, (pass == 0) ? -1.0f : 1.0f, &ro, &rd);
		else if (cam->stereo_mode == 2)
		{
			int halfw = width / 2;
			float eye = (x < halfw) ? -1.0f : 1.0f;
			float lx = (x < halfw) ? ((float)x + xoff) : ((float)(x - halfw) + xoff);
			float snx = (lx * (2.0f / (float)halfw)) - 1.0f;
			make_eye_ray(cam, snx, ny, eye, &ro, &rd);
		}
		else
		{
			ro = V3(cam->origin);
			rd = norm3(V3(cam->center) + V3(cam->u) * nx + V3(cam->v) * ny - ro);
		}
		float3 c = trace_one_ray(ro, rd, objs, nobj, lights, nlight, ambient,
				&seed, tex);
		if (cam->stereo_mode == 1)
		{
			if (pass == 0)
				rgb.x = c.x;
			else
			{
				rgb.y = c.y;
				rgb.z = c.z;
			}
		}
		else
			rgb = c;
	}
	out[id * 3 + 0] = rgb.x;
	out[id * 3 + 1] = rgb.y;
	out[id * 3 + 2] = rgb.z;
}
