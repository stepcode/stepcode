#include <iostream>
#include <string>
#include "cleditor/STEPfile.h"
#include "clstepcore/Registry.h"
#include "clstepcore/instmgr.h"

#ifdef _WIN32
int main() {
    return 0;
}
#else
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>

void NoSchema( Registry & ) {
}

// Writing to a file that cannot be created is reported as an error.
int main() {
    char dir[] = "/tmp/sc_unwritable_XXXXXX";
    if( !mkdtemp( dir ) || chmod( dir, 0500 ) != 0 ) {
        std::cerr << "cannot make a read-only directory\n";
        return 1;
    }
    std::string path = std::string( dir ) + "/out.stp";
    Severity sev;
    {
        Registry reg( NoSchema );
        InstMgr im;
        STEPfile sfile( reg, im, "", false );
        sev = sfile.WriteExchangeFile( path, 0, 1 );
    }
    chmod( dir, 0700 );
    unlink( path.c_str() );
    rmdir( dir );
    if( sev >= SEVERITY_WARNING ) {
        std::cerr << "writing " << path << " reported severity " << sev << "\n";
        return 1;
    }
    return 0;
}
#endif
