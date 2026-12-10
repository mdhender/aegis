//
// aegis - project change supervisor
// Copyright (C) 1999, 2000, 2002-2008, 2011, 2012, 2014 Peter Miller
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
#include <common/sizeof.h>
#include <common/trace.h>
#include <libaegis/change.h>
#include <libaegis/project.h>


change::pointer
change::create(project *a_pp, long a_number)
{
    return pointer(new change(a_pp, a_number));
}


change::change(project *a_pp, long a_number) :
    architecture_name(0),
    bogus(false),
    cstate_data(0),
    cstate_filename(),
    cstate_is_a_new_file(false),
    development_directory_resolved(),
    development_directory_unresolved(),
    fstate_data(0),
    fstate_filename(),
    fstate_is_a_new_file(false),
    fstate_stp(0),
    fstate_uuid_stp(0),
    integration_directory_resolved(),
    integration_directory_unresolved(),
    lock_magic(0),
    logfile(),
    number(a_number),
    pconf_data(0),
    pfstate_data(0),
    pfstate_filename(),
    pfstate_stp(0),
    pfstate_uuid_stp(0),
    pp(a_pp->copy()),
    project_specific_setenv_performed(false),
    reference_count(1),
    top_path_resolved(0),
    top_path_unresolved(0)
{
    trace(("change::change(pp = %p, number = %ld)\n{\n", pp, number));
    assert(number >= 1 || number == MAGIC_ZERO);
    for (size_t n = 0; n < SIZEOF(file_list); ++n)
            file_list[n] = 0;
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
