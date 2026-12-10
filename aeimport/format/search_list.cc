//
// aegis - project change supervisor
// Copyright (C) 2001, 2002, 2004-2006, 2008, 2012, 2014 Peter Miller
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

#include <common/debug.h>
#include <common/str_list.h>

#include <aeimport/format/search_list.h>


format_search_list::~format_search_list()
{
    delete [] item;
}


format_search_list::format_search_list(void) :
    item(0),
    length(0),
    maximum(0)
{
}


format_search_list::pointer
format_search_list::create(void)
{
    return pointer(new format_search_list());
}


void
format_search_list::append(format_search_ty *fsp)
{
    if (length >= maximum)
    {
        maximum = maximum * 2 + 8;
        format_search_ty **new_item = new format_search_ty * [maximum];
        for (size_t j = 0; j < length; ++j)
            new_item[j] = item[j];
        delete [] item;
        item = new_item;
    }
    item[length++] = fsp;
}


void
format_search_list::staff(nstring_list &sl)
{
    for (size_t j = 0; j < length; ++j)
        format_search_staff(item[j], sl);
}


void
format_search_list::validate(void)
{
    for (size_t j = 0; j < length; ++j)
        format_search_validate(item[j]);
}


format_search_ty *
format_search_list::query(const nstring &filename)
{
    for (size_t j = 0; j < length; ++j)
    {
        format_search_ty *fsp = item[j];
        if (fsp->filename_logical == filename)
            return fsp;
    }
    return NULL;
}


// vim: set ts=8 sw=4 et :
