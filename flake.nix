{
  description = "Gomoku in C with raylib";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      forAllSystems = nixpkgs.lib.genAttrs [
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];
    in
    {
      devShells = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          default = pkgs.mkShell {
            packages = with pkgs; [
              gcc
              gnumake
              raylib
              pkg-config
            ];
          };
        });

      packages = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          default = pkgs.stdenv.mkDerivation {
            pname = "gomoku";
            version = "0.0.1";
            src = ./src;

            nativeBuildInputs = with pkgs; [
              pkg-config
            ];

            buildInputs = with pkgs; [
              raylib
            ];

           
            buildPhase = ''
                $CC -O2 -Wall -Wextra -std=c17 src/*.c -o gomoku $(pkg-config --cflags --libs raylib)
            '';

            installPhase = ''
              mkdir -p $out/bin
              cp gomoku $out/bin/
            '';
          };
        });
    };
}

