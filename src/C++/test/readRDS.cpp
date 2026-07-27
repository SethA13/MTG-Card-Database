// #include <Rcpp.h>

// using namespace Rcpp;



// #include "Rcpp.h"

// // [[Rcpp::export]]
// int fibonacci(const int x) {
//    if (x < 2) return(x);
//    return (fibonacci(x - 1)) + fibonacci(x - 2);
//    std::cout << "Hello, World!" << std::endl;
//    std::cout << x << std::endl;
//    return 0;
// }

// /*** R
// system.time(print(fibonacci(30)))
// */

// int main() {
//     std::cout << "Hello, World!" << std::endl;
//     int x = fibonacci(30);
//     std::cout << x << std::endl;

//     /*** R
//     system.time(print(fibonacci(30)))
//     */

//    return 0;
// }


#include <RInside.h>                    // for the embedded R via RInside

int main(int argc, char *argv[]) {

    RInside R(argc, argv);              // create an embedded R instance

    R["txt"] = "Hello, world!\n";	    // assign a char* (string) to 'txt'

    R.parseEvalQ("cat(txt)");           // eval the init string, ignoring any returns

    exit(0);
}
