{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    bashInteractive
    cmake
    ninja
    gcc
    gdb
    clang-tools
  ];
}
