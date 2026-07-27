CXX = g++
RCPP_PATH = /nix/store/54sf7yiv0r8lp37881gxmx85xfn2kccx-r-Rcpp-1.0.11
RInside_PATH = /nix/store/j2dg4ayfslzx9fqgbpmgvx6ic1s60gmq-r-RInside-0.2.18
R_PATH = /nix/store/x4d7qzm68dgyyfj7hayy939ns59ncfyq-R-4.3.2
CXXFLAGS = -I$(RCPP_PATH)/library/Rcpp/include -I$(RInside_PATH)/library/RInside/include -I$(R_PATH)/lib/R/include
LDFLAGS = -L$(R_PATH)/lib/R/lib -lR -L$(RInside_PATH)/library/RInside/lib -lRInside

all: readRDS

readRDS: readRDS.cpp
	$(CXX) $(CXXFLAGS) -o readRDS readRDS.cpp $(LDFLAGS)

clean:
	rm -f readRDS