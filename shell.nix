{ pkgs ? import <nixpkgs> { } }:

pkgs.mkShell
  {
    nativeBuildInputs = [
      pkgs.meson
      pkgs.ninja
      pkgs.pkg-config

      pkgs.clang-tools
      pkgs.gcc
    ];

    buildInputs = [
      pkgs.libedit
    ];

    shellHook = ''
    '';
  }
