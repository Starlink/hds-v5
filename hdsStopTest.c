/*
*+
*  Name:
*     hdsStopTest

*  Purpose:
*     Test that hdsStop closes every open container file.

*  Description:
*     Opens one container file several times, as an application does
*     when it reopens its parameter file, and locates a component in it.
*     It then calls hdsStop and checks that no HDF5 identifiers remain
*     open and that HDS can still open the file afterwards.

*  Copyright:
*     Copyright (C) 2026 Association of Universities for Research in Astronomy

*  Licence:
*     Redistribution and use in source and binary forms, with or
*     without modification, are permitted provided that the following
*     conditions are met:
*
*     - Redistributions of source code must retain the above copyright
*       notice, this list of conditions and the following disclaimer.
*
*     - Redistributions in binary form must reproduce the above
*       copyright notice, this list of conditions and the following
*       disclaimer in the documentation and/or other materials
*       provided with the distribution.
*
*     - Neither the name of the {organization} nor the names of its
*       contributors may be used to endorse or promote products
*       derived from this software without specific prior written
*       permission.
*
*     THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
*     CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
*     INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
*     MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
*     DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
*     CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
*     SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
*     LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
*     USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
*     AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
*     LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
*     IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
*     THE POSSIBILITY OF SUCH DAMAGE.

*-
*/

#if HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>

#include "hdf5.h"
#include "ems.h"
#include "sae_par.h"
#include "hds1.h"
#include "dat1.h"
#include "hds.h"

int main( void ) {
   const char path[] = "hds_stop_test";
   HDSLoc *loc = NULL;
   HDSLoc *loc1 = NULL;
   HDSLoc *loc2 = NULL;
   HDSLoc *loc3 = NULL;
   HDSLoc *comp = NULL;
   hdsdim dim[1] = { 0 };
   int status = SAI__OK;
   int nfiles;
   ssize_t nids;

   hdsNew( path, "HDS_STOP", "TEST", 0, dim, &loc, &status );
   datNew0I( loc, "VALUE", &status );
   datAnnul( &loc, &status );

   hdsOpen( path, "UPDATE", &loc1, &status );
   hdsOpen( path, "UPDATE", &loc2, &status );
   hdsOpen( path, "UPDATE", &loc3, &status );
   datFind( loc3, "VALUE", &comp, &status );
   if( status != SAI__OK ) {
      printf( "hdsStopTest: could not set up the test file\n" );
      return EXIT_FAILURE;
   }

   hdsStop( &status );
   if( status != SAI__OK ) {
      printf( "hdsStopTest: hdsStop failed\n" );
      return EXIT_FAILURE;
   }

   nfiles = hds1CountFiles();
   nids = H5Fget_obj_count( H5F_OBJ_ALL, H5F_OBJ_ALL );
   if( nfiles != 0 || nids != 0 ) {
      printf( "hdsStopTest: %d container files and %zd HDF5 identifiers "
              "remain open after hdsStop\n", nfiles, nids );
      return EXIT_FAILURE;
   }

   hdsOpen( path, "UPDATE", &loc, &status );
   hdsErase( &loc, &status );
   if( status != SAI__OK ) {
      printf( "hdsStopTest: could not reopen the file after hdsStop\n" );
      return EXIT_FAILURE;
   }

   printf( "hdsStopTest: passed\n" );
   return EXIT_SUCCESS;
}
