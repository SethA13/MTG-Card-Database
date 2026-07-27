{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  buildInputs = with pkgs; [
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
    clang-tools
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

    # keep this line if you use bash
    pkgs.bashInteractive
  ];
}
