{
  description = "MTG database program";

  outputs = {nixpkgs, ...}: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    devShells.${system}.default = pkgs.mkShell rec {
      nativeBuildInputs = with pkgs; [
        curl.dev
        curl
        stb
        wayland
      ];
      buildOutputs = with pkgs; [
        curl.dev
        curl
        stb
        wayland
      ];
      packages = with pkgs; [
        # R packages
        R
        rstudio
        rPackages.tidyverse
        rPackages.ggplot2
        rPackages.ggbeeswarm
        rPackages.ggthemes
        rPackages.devtools
        rPackages.scryr
        rPackages.RInside
        rPackages.Rcpp
        rPackages.curl

        # C++ Libraries and resources
        boost
        cmake
        cppcheck
        curl
        freeglut
        gcc
        gdb
        glew
        glfw
        glm
        imgui
        libGL
        libGLU
        libxml2
        libxmlb
        mesa
        pkg-config
        stb
        sqlitecpp
        valgrind

        # Python packages and resources
        python312
        python312Packages.requests
        python312Packages.beautifulsoup4
        python312Packages.urllib3

        # Additional programs
        feh
      ];
      shellHook = ''
                  export LD_LIBRARY_PATH="$(nix-build '<nixpkgs>' -A wayland)/lib"
                  '';
    };
   };
}
