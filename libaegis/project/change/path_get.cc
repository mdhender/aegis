//
//      aegis - project change supervisor
//      Copyright (C) 2006, 2008, 2011, 2012, 2014 Peter Miller
//
//      This program is free software; you can redistribute it and/or modify
//      it under the terms of the GNU General Public License as published by
//      the Free Software Foundation; either version 3 of the License, or
//      (at your option) any later version.
//
//      This program is distributed in the hope that it will be useful,
//      but WITHOUT ANY WARRANTY; without even the implied warranty of
//      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//      GNU General Public License for more details.
//
//      You should have received a copy of the GNU General Public License
//      along with this program. If not, see
//      <http://www.gnu.org/licenses/>.
//

#include <common/trace.h>
#include <libaegis/change.h>
#include <libaegis/project.h>
#include <libaegis/zero.h>


nstring
project::change_path_get(long n)
{
    trace(("project::change_path_get(this = %p, n = %ld)\n{\n",
        this, n));
    n = magic_zero_decode(n);
    nstring s;
    if (n == TRUNK_CHANGE_NUMBER)
        s = nstring::format("%s/trunk", info_path_get()->str_text);
    else
    {
        s =
            nstring::format
            (
                "%s/%ld/%3.3ld",
                changes_path_get()->str_text,
                n / 100,
                n
            );
    }
    trace(("return %s;\n", s.quote_c().c_str()));
    trace(("}\n"));
    return s;
}


// vim: set ts=8 sw=4 et :
