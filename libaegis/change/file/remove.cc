//
// aegis - project change supervisor
// Copyright (C) 1999, 2003-2008, 2011, 2012, 2014 Peter Miller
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

#include <common/symtab.h>
#include <common/trace.h>
#include <libaegis/change/file.h>


void
change::file_remove(string_ty *file_name)
{
    file_remove(nstring(file_name));
}


void
change::file_remove(const nstring &file_name)
{
    trace(("%s\n{\n", __PRETTY_FUNCTION__));
    trace(("this = %p\n", this));
    trace_string(file_name);
    fstate_ty *fsdp = fstate_get();
    assert(fsdp->src);
    assert(fstate_stp);
    fstate_stp->remove(file_name);
    for (size_t j = 0; j < fsdp->src->length; ++j)
    {
        fstate_src_ty *src_data = fsdp->src->list[j];
        if (nstring(src_data->file_name) != file_name)
            continue;
        if (src_data->uuid)
            fstate_uuid_stp->remove(src_data->uuid);
        fstate_src_type.free(src_data);
        fsdp->src->list[j] =
            fsdp->src->list[--fsdp->src->length];
        break;
    }
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
