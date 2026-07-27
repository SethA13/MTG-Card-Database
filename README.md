# MTG Card Database

A local-first C++ desktop application for hobbyists to manage and query 
their Magic: The Gathering card collections.

## Features
- Relational database schema supporting complex card queries and filtering
- Interactive GUI built with Dear ImGui and OpenGL/GLFW
- Embedded R runtime (RInside/Rcpp) for data processing and analytics
- Card image retrieval and local caching
- CSV-based data ingestion and normalization

## Dependencies
- C++17
- CMake
- OpenGL / GLFW
- Dear ImGui
- RInside / Rcpp
- R (with scryr and tidyverse packages)

## Build
```bash
nix develop  # Enter the reproducible dev environment
cmake -B build && cmake --build build
```

## Status
Under active rewrite. Core database, GUI, and R integration are functional. 
Architecture is being restructured for improved modularity.
