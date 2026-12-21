{
  description = "Advent of Code: C++ and Haskell";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" "x86_64-darwin" "aarch64-darwin" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      devShells = forAllSystems (pkgs:
        let
          ghc = pkgs.haskellPackages.ghcWithPackages (hp: with hp; [
            array
            bytestring
            containers
            unordered-containers
            hashable
            text
            vector
            split
            mtl
            megaparsec
            parsec
            linear
            heap
            search-algorithms
          ]);
        in
        {
          default = pkgs.mkShell {
            packages = [
              # C++
              pkgs.clang              
              pkgs.clang-tools
              pkgs.cmake
              pkgs.gnumake
              pkgs.ninja
              pkgs.boost
              pkgs.fmt

              # Haskell
              ghc
              pkgs.cabal-install
              pkgs.haskellPackages.haskell-language-server
              pkgs.haskellPackages.ormolu
              pkgs.haskellPackages.hlint
            ] ++ pkgs.lib.optionals pkgs.stdenv.isLinux [
              pkgs.gcc
              pkgs.gdb
              pkgs.valgrind
            ];

            shellHook = ''
              echo "clang++ $(clang++ --version | head -1 | awk '{print $NF}'), ghc $(ghc --numeric-version)"
            '';
          };
        });

      formatter = forAllSystems (pkgs: pkgs.nixpkgs-fmt);
    };
}

