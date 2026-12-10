cmake_minimum_required( VERSION 3.12 )

# executable is ${EXE}, input file is ${INFILE}
# An aggregate bound that names an attribute is written as its EXPRESS text,
# and the same on every run.

set( ofile "entity/SdaiGrid.cc" )
foreach( run run1 run2 )
  file( REMOVE_RECURSE ${run} )
  file( MAKE_DIRECTORY ${run} )
  execute_process( COMMAND ${EXE} ${INFILE}
    WORKING_DIRECTORY ${run}
    RESULT_VARIABLE CMD_RESULT )
  if( NOT ${CMD_RESULT} EQUAL 0 )
    message( FATAL_ERROR "Error running ${EXE} on ${INFILE}" )
  endif( NOT ${CMD_RESULT} EQUAL 0 )
  file( READ ${run}/${ofile} cxx_${run} )
endforeach( run run1 run2 )

if( NOT cxx_run1 MATCHES "SetBound2FromExpressFuncall\\( \"u_upper\" \\)" )
  message( FATAL_ERROR "bound naming an attribute was not written as its text" )
endif( NOT cxx_run1 MATCHES "SetBound2FromExpressFuncall\\( \"u_upper\" \\)" )

if( NOT cxx_run1 STREQUAL cxx_run2 )
  message( FATAL_ERROR "exp2cxx output differs from run to run" )
endif( NOT cxx_run1 STREQUAL cxx_run2 )

# Local Variables:
# tab-width: 8
# mode: cmake
# indent-tabs-mode: t
# End:
# ex: shiftwidth=2 tabstop=8
