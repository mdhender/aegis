//
// aegis - project change supervisor
// Copyright (C) 2004-2008, 2013 Peter Miller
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

#include <libaegis/change/identifi_sub.h>


bool
change_identifier_subset::is_set(void)
    const
{
    return
        (
            cp
        ||
            baseline
        ||
            change_number != 0
        ||
            delta_date != NO_TIME_SET
        ||
            !delta_name.empty()
        ||
            delta_number != -1
        );
}


// vim: set ts=8 sw=4 et :
