#ifndef HEADERSECTIONREADER_H
#define HEADERSECTIONREADER_H

#include <iostream>
#include <fstream>

#include "judyL2Array.h"
#include "cllazyfile/sectionReader.h"
#include "cllazyfile/lazyTypes.h"

#include "sc_export.h"

///differs from the lazyDataSectionReader in that all instances are always loaded
class SC_LAZYFILE_EXPORT headerSectionReader: public sectionReader {
    protected:
        instancesLoaded_t * _headerInstances;

        /// must derive from this class
        headerSectionReader( lazyFileReader * parent, std::ifstream & file, std::streampos start, sectionID sid ):
            sectionReader( parent, file, start, sid ) {
            _headerInstances = new instancesLoaded_t;
        }
    public:
        instancesLoaded_t * getInstances() const {
            return _headerInstances;
        }

        virtual ~headerSectionReader() {
            _headerInstances->clear( true );
	    delete _headerInstances;
        }
};

// lazyFileReader.h includes this header through p21HeaderSectionReader.h
#include "cllazyfile/lazyFileReader.h"

#endif  //HEADERSECTIONREADER_H
