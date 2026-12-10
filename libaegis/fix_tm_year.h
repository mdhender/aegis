//
// aegis - project change supervisor
// Copyright (C) 2014 Peter Miller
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
// You should have received a copy of the GNU General Public License along
// with this program. If not, see <http://www.gnu.org/licenses/>.
//

#ifndef LIBAEGIS_FIX_TM_YEAR_H
#define LIBAEGIS_FIX_TM_YEAR_H

/**
  * The fix_tm_year function is used to turn a year number (1900...2099)
  * or a year without a century (00..99) into a value suitable for use
  * as struct tm::tm_year.
  *
  * @param ccyy
  *     The year as the human sees it
  * @returns
  *     The year as tm:;tm_year sees it.
  */
int fix_tm_year(int ccyy);


// vim: set ts=8 sw=4 et :
#endif // LIBAEGIS_FIX_TM_YEAR_H
