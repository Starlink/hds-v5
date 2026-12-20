/*
*+
*  Name:
*     dat1InitHDF5

*  Purpose:
*     Initialise/configure HDF5 for use from HDS

*  Language:
*     Starlink ANSI C

*  Type of Module:
*     Library routine

*  Invocation:
*     dat1InitHDF5();

*  Arguments:
*     None

*  Description:
*     Sets up the HDF5 library for use from Starlink. For example,
*     clears error output handlers such that HDF5 errors can be
*     caught by EMS and not printed to standard error.
*
*     It also creates the file access property list that HDS uses
*     whenever it opens or creates a file (see dat1FileAccess).  This
*     disables HDF5 file locking: HDS lets a file that is open for
*     reading be opened again for writing, which the locks would
*     prevent.

*  Authors:
*     TIMJ: Tim Jenness (Cornell)
*     {enter_new_authors_here}

*  Notes:
*     None

*  History:
*     2014-08-20 (TIMJ):
*        Initial version
*     {enter_further_changes_here}

*  Copyright:
*     Copyright (C) 2014 Cornell University
*     All Rights Reserved.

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

*  Bugs:
*     {note_any_bugs_here}
*-
*/

#include "hdf5.h"
#include <pthread.h>
#include "dat1.h"

static pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;

/* The file access property list used for every file HDS opens. */
static hid_t Dat1_fapl = H5I_INVALID_HID;

void dat1InitHDF5(void) {
  static int DONE = 0;

  /* Serialise entry to this function by locking a mutex. */
  pthread_mutex_lock( &mutex1 );

  /* Return immediately if HDF5 has already been initialised for use with HDS. */
  if(! DONE ) {

  /* Disable automatic printing of HDF5 errors */
     H5Eset_auto( H5P_DEFAULT, NULL, NULL );

  /* Create the file access property list, with file locking disabled. */
     Dat1_fapl = H5Pcreate( H5P_FILE_ACCESS );
     if( Dat1_fapl >= 0 ) H5Pset_file_locking( Dat1_fapl, 0, 1 );

     DONE = 1;
  }

  /* Unlock the mutex so that any waiting threads can call this function. */
  pthread_mutex_unlock( &mutex1 );

}

/* Return the file access property list for opening and creating HDS
   container files, initialising HDF5 for HDS first if necessary. The
   list belongs to HDS and must not be closed by the caller. */
hid_t dat1FileAccess(void) {
  dat1InitHDF5();
  return Dat1_fapl;
}
