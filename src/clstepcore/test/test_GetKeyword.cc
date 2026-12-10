#include <iostream>
#include <sstream>
#include "clstepcore/read_func.h"

// GetKeyword on a stream with nothing left to read returns an empty keyword
// and reports no error.
int main() {
    std::istringstream in( "" );
    ErrorDescriptor err;
    const char * keyword = GetKeyword( in, ";( /\\", err );
    if( keyword[0] != '\0' || err.severity() != SEVERITY_NULL ) {
        std::cerr << "GetKeyword on an empty stream returned '" << keyword
                  << "' with severity " << err.severity() << "\n";
        return 1;
    }
    return 0;
}
