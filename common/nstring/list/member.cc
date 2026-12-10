//
// aegis - project change supervisor
// Copyright (C) 2005, 2006, 2008, 2014 Peter Miller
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

#include <algorithm>

#include <common/nstring/list.h>


bool
nstring_list::member(const nstring &arg)
    const
{
    content_t::const_iterator it =
        std::find(content.begin(), content.end(), arg);
    return (it != content.end());
}


// vim: set ts=8 sw=4 et :
