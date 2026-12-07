#include "clstepcore/create_Aggr.h"
#include "clstepcore/STEPaggregate.h"

STEPaggregate * create_EnumAggregate() {
    return new EnumAggregate;
}

STEPaggregate * create_GenericAggregate() {
    return new GenericAggregate;
}

STEPaggregate * create_EntityAggregate() {
    return new EntityAggregate;
}

STEPaggregate * create_SelectAggregate() {
    return new SelectAggregate;
}

STEPaggregate * create_StringAggregate() {
    return new StringAggregate;
}

STEPaggregate * create_BinaryAggregate() {
    return new BinaryAggregate;
}

STEPaggregate * create_RealAggregate() {
    return new RealAggregate;
}

STEPaggregate * create_IntAggregate() {
    return new IntAggregate;
}
