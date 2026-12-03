let
  pkgs = import <nixpkgs> {};
in
  pkgs.mkShell {
    packages = [
      pkgs.gcc
      pkgs.gdb
      pkgs.cmake
      pkgs.pkg-config
      pkgs.meson
      pkgs.ninja
      pkgs.fmt
    ];
  }
