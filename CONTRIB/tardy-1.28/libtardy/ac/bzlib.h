//
// tardy - a tar post-processor
// Copyright (C) 2012 Peter Miller
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 3 of the License, or (at
// your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
// General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//

#ifndef LIBTARDY_AC_BZLIB_H
#define LIBTARDY_AC_BZLIB_H

#include <libtardy/config.h>

#ifdef HAVE_BZLIB_H
#include <bzlib.h>
#else
#error "You must have libbz2 installed in order to build Tardy."
#endif

#ifndef HAVE_BZ2_STRERROR
const char *BZ2_strerror(int n);
#endif

// vim: set ts=8 sw=4 et :
#endif // LIBTARDY_AC_BZLIB_H
