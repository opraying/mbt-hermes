{
  description = "mbt-hermes — MoonBit Hermes JS/TS/HBC/SHUnit engine bindings";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/ef34387ddd751e1ab8857adf4676492d32eb24ec";
    moonbit-overlay.url = "github:moonbit-community/moonbit-overlay/dd4b15dc1801c954b571322598a943c577b5bca1";
  };

  outputs =
    { nixpkgs, moonbit-overlay, ... }:
    let
      systems = [
        "aarch64-darwin"
        "x86_64-darwin"
        "aarch64-linux"
        "x86_64-linux"
      ];
      forEachSystem = nixpkgs.lib.genAttrs systems;
    in
    {
      devShells = forEachSystem (
        system:
        let
          pkgs = import nixpkgs {
            inherit system;
            config.allowUnfree = true;
          };
          moonbitToolchain = moonbit-overlay.packages.${system}.latest or null;
        in
        {
          default = pkgs.mkShellNoCC {
            packages = [
              pkgs.git
              pkgs.cmake
              pkgs.ninja
              pkgs.pkg-config
              pkgs.python3
              pkgs.curl
            ]
            ++ pkgs.lib.optionals (moonbitToolchain != null) [
              moonbitToolchain
            ];
            shellHook = ''
              # Compile C stubs with Xcode clang on Apple (never Nix clang wrapper).
              echo "mbt-hermes: moon=$(command -v moon || echo missing) cmake=$(command -v cmake || echo missing)"
            '';
          };
        }
      );
    };
}
