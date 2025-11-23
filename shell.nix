{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  buildInputs = with pkgs; [
    python3
    imagemagick
    python3Packages.opencv4
    python3Packages.numpy
    python3Packages.tqdm
    zsh
  ];

  shellHook = ''
    exec zsh
  '';
}
