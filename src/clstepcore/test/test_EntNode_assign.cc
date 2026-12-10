#include <cstring>
#include <iostream>
#include "clstepcore/complexSupport.h"

// Assigning an EntNode to itself leaves it unchanged.
int main() {
    EntNode node( "Cartesian_Point" );
    EntNode & same = node;
    node = same;
    if( strcmp( node.Name(), "cartesian_point" ) != 0 ) {
        std::cerr << "self-assignment changed the name to '" << node.Name() << "'\n";
        return 1;
    }
    return 0;
}
