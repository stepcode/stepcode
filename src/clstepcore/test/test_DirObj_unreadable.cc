#include <iostream>
#include "clutils/dirobj.h"

#ifdef _WIN32
int main() {
    return 0;
}
#else
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>

// Loading a directory that cannot be read reports failure instead of
// reading entries from a null DIR.
int main() {
    char dir[] = "/tmp/sc_dirobj_XXXXXX";
    if( !mkdtemp( dir ) || chmod( dir, 0300 ) != 0 ) {
        std::cerr << "cannot make an unreadable directory\n";
        return 1;
    }
    DirObj d( "" );
    bool loaded = d.LoadDirectory( dir );
    chmod( dir, 0700 );
    rmdir( dir );
    if( loaded ) {
        std::cerr << "LoadDirectory claimed to read an unreadable directory\n";
        return 1;
    }
    return 0;
}
#endif
