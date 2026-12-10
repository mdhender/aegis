//
// aegis - project change supervisor
// Copyright (C) 1999, 2000, 2002, 2004-2008, 2012, 2014 Peter Miller
// Copyright (C) 2007, 2008 Walter Franzini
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

#include <common/mem.h>
#include <common/str_list.h>
#include <common/symtab.h>
#include <common/trace.h>
#include <libaegis/change.h>
#include <libaegis/project.h>


void
change::reference_count_down(void)
{
    trace(("change::reference_count_down(this = %p)\n{\n", this));
    assert(reference_count >= 1);
    --reference_count;
    if (reference_count <= 0)
        delete this;
    trace(("}\n"));
}


change::~change()
{
    trace(("change::~change(this = %p)\n{\n", this));
    assert(pp);
    pp->free();
    if (cstate_data)
        cstate_type.free(cstate_data);
    if (fstate_data)
        fstate_type.free(fstate_data);
    if (fstate_stp)
        delete fstate_stp;
    if (fstate_uuid_stp)
        delete fstate_uuid_stp;
    if (pfstate_data)
        fstate_type.free(pfstate_data);
    if (pfstate_stp)
        delete pfstate_stp;
    if (pfstate_uuid_stp)
        delete pfstate_uuid_stp;
    if (top_path_unresolved)
        str_free(top_path_unresolved);
    if (top_path_resolved)
        str_free(top_path_resolved);
    if (pconf_data)
        pconf_type.free(pconf_data);
    for (size_t j = 0; j < view_path_MAX; ++j)
    {
        if (file_list[j])
        {
            delete file_list[j];
            file_list[j] = NULL;
        }
    }
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
