{
  description = "C++ Dev Environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs =
    { self, nixpkgs }:
    let
      system = "x86_64-linux"; # Change this if you're on ARM
      pkgs = nixpkgs.legacyPackages.${system};
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        nativeBuildInputs = with pkgs; [
          clang-tools
          gcc
        ];

        shellHook = ''
          echo "Entering C++ dev environment..."
          # This helps clangd find the standard library headers on NixOS
          export CPATH="${
            pkgs.lib.makeSearchPathOutput "dev" "include" [
              pkgs.stdenv.cc.cc
              pkgs.glibc.dev
            ]
          }:$CPATH"
        '';
      };
    };
}
