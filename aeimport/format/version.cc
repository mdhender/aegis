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

#include <common/ac/assert.h>

#include <common/debug.h>
#include <common/mem.h>

#include <aeimport/format/version.h>
#include <aeimport/format/version_list.h>


format_version::format_version() :
    filename_physical(),
    filename_logical(),
    edit(),
    when(0),
    who(),
    description(),
    before(NULL),
    after(NULL),
    after_branch(0),
    dead(false)
{
}


format_version::pointer
format_version::create(void)
{
    return pointer(new format_version());
}


format_version::~format_version()
{
    before = NULL;
    after = NULL;
}


void
format_version::validate(void)
    const
{
    assert(valid());
}


bool
format_version::valid(void)
    const
{
    return
        (
            filename_physical.valid()
        &&
            filename_logical.valid()
        &&
            edit.valid()
        &&
            who.valid()
        &&
            description.valid()
        &&
            tag.valid()
        &&
            after->valid()
        );
}


// vim: set ts=8 sw=4 et :
