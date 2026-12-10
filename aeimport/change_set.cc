//
//      aegis - project change supervisor
//      Copyright (C) 2001, 2002, 2004-2006, 2008, 2012, 2014 Peter Miller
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

#include <common/ac/assert.h>

#include <common/debug.h>

#include <aeimport/change_set.h>


change_set_ty::change_set_ty() :
    when(0)
{
}


change_set_ty::~change_set_ty()
{
}


bool
change_set_ty::valid(void)
    const
{
    return
        (
            who.valid()
        &&
            description.valid()
        &&
            file.valid()
        &&
            tag.valid()
        );
}


void
change_set_ty::validate(void)
    const
{
    assert(valid());
}


// vim: set ts=8 sw=4 et :
