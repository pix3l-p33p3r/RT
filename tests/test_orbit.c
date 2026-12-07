/* Orbit around Z: (x, y) -> (x cos - y sin, x sin + y cos). */
#include <math.h>
#include <stdio.h>

#define EPS 1e-4f

static void	orbit_xy(float hx, float hy, float w, int tick,
		float *x, float *y)
{
	float	a;
	float	c;
	float	s;

	a = w * (float)tick;
	c = cosf(a);
	s = sinf(a);
	*x = hx * c - hy * s;
	*y = hx * s + hy * c;
}

static int	near(float a, float b)
{
	if (a < b - EPS || a > b + EPS)
		return (0);
	return (1);
}

static int	mercury_matches_jpl(void);

int	main(void)
{
	float	x;
	float	y;

	orbit_xy(2.0f, 0.0f, 0.5f, 0, &x, &y);
	if (!near(x, 2.0f) || !near(y, 0.0f))
		return (1);
	orbit_xy(2.0f, 0.0f, (float)M_PI / 2.0f, 1, &x, &y);
	if (!near(x, 0.0f) || !near(y, 2.0f))
		return (1);
	orbit_xy(2.0f, 0.0f, (float)M_PI * 2.0f, 1, &x, &y);
	if (!near(x, 2.0f) || !near(y, 0.0f))
		return (1);
	if (!mercury_matches_jpl())
		return (1);
	printf("orbit ok\n");
	return (0);
}

static float	solve_e(float mean, float ecc)
{
	float	e;
	int		n;

	e = mean;
	n = 0;
	while (n < 8)
	{
		e = e - (e - ecc * sinf(e) - mean) / (1.0f - ecc * cosf(e));
		n++;
	}
	return (e);
}

static int	mercury_matches_jpl(void)
{
	float	ecc;
	float	inc;
	float	om;
	float	w;
	float	m;
	float	a;
	float	e;
	float	xo;
	float	yo;
	float	x1;
	float	y1;
	float	x;
	float	y;
	float	z;

	ecc = 0.205637412f;
	inc = 7.00336884f * (float)M_PI / 180.0f;
	om = 48.2971610f * (float)M_PI / 180.0f;
	w = 29.2004978f * (float)M_PI / 180.0f;
	m = 55.8459545f * (float)M_PI / 180.0f;
	a = 57908964.4f / 149597870.7f;
	e = solve_e(m, ecc);
	xo = a * (cosf(e) - ecc);
	yo = a * sqrtf(1.0f - ecc * ecc) * sinf(e);
	x1 = xo * cosf(w) - yo * sinf(w);
	y1 = xo * sinf(w) + yo * cosf(w);
	x = x1 * cosf(om) - y1 * cosf(inc) * sinf(om);
	y = x1 * sinf(om) + y1 * cosf(inc) * cosf(om);
	z = y1 * sinf(inc);
	if (!near(x, -0.3217348f) || !near(y, 0.1455997f))
		return (0);
	if (!near(z, 0.0414073f))
		return (0);
	return (1);
}
