{
  description = "Wisp";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      systems = ["x86_64-linux" "aarch64-linux"];
      forAllSystems = f:
        nixpkgs.lib.genAttrs systems (system:
          f {
            pkgs = import nixpkgs { inherit system; };
          });
    in
      {
        packages = forAllSystems ({ pkgs }: {
          default = pkgs.stdenv.mkDerivation {
            pname = "wisp";
            version = "0.1.0";
            src = ./.;

            nativeBuildInputs = with pkgs; [
              meson
              ninja
              pkg-config
            ];

            buildInputs = with pkgs; [
              libedit
            ];

          };
        });

        devShells = forAllSystems ({ pkgs }: {
          default = import ./shell.nix { inherit pkgs; };
        });
      };
}
