{ pkgs, inputs, ... }:
let
  system = pkgs.stdenv.hostPlatform.system;
  pkgs2405 = import inputs.nixpkgs-2405 {
    inherit system;
    config.allowUnfree = true;
  };
  # Clover (mesa.icd) is OpenCL 1.1 and loses to rusticl. Ship rusticl + NEO only.
  icdDir = pkgs.runCommand "rt-opencl-vendors" { } ''
    mkdir -p $out/etc/OpenCL/vendors
    ln -s ${pkgs2405.mesa.opencl}/etc/OpenCL/vendors/rusticl.icd \
      $out/etc/OpenCL/vendors/rusticl.icd
    ln -s ${pkgs.intel-compute-runtime}/etc/OpenCL/vendors/intel-neo.icd \
      $out/etc/OpenCL/vendors/intel-neo.icd
  '';
in
{
  packages = [
    pkgs.gcc
    pkgs.gnumake
    pkgs.pkg-config
    pkgs.libx11
    pkgs.libxext
    pkgs.zlib
    pkgs.libbsd
    pkgs.ocl-icd
    pkgs.opencl-headers
    pkgs.clinfo
    pkgs2405.mesa.opencl
    pkgs.intel-compute-runtime
  ];

  env = {
    OCL_ICD_VENDORS = "${icdDir}/etc/OpenCL/vendors";
    OPENCL_VENDOR_PATH = "${icdDir}/etc/OpenCL/vendors";
    # Mesa 24.05 loads gcc 13 libstdc++. NEO needs GLIBCXX_3.4.35 (gcc 16).
    # Applied only to ./rt_ocl: host glibc 2.35 cannot load this library.
    RT_LIBSTDCXX = "${pkgs.stdenv.cc.cc.lib}/lib/libstdc++.so.6";
    # radeonsi only. iris prints the incomplete-OpenCL warning; NEO owns the iGPU.
    RUSTICL_ENABLE = "radeonsi";
    RT_NIX_OPENCL = "1";
  };

  enterShell = ''
    echo "RT 42 OpenCL dual-GPU dev shell (rusticl + Intel NEO)"
  '';
}
