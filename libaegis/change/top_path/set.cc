//
// aegis - project change supervisor
// Copyright (C) 2000, 2002-2009, 2012, 2014 Peter Miller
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

#include <common/trace.h>
#include <libaegis/arglex2.h>
#include <libaegis/change.h>
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/sub.h>


void
change::top_path_set(string_ty *s)
{
    top_path_set(nstring(s));
}


void
change::top_path_set(const nstring &s)
{
    trace(("%s\n{\n",  __PRETTY_FUNCTION__));

    //
    // To cope with automounters, directories are stored as given,
    // or are derived from the home directory in the passwd file.
    // Within aegis, pathnames have their symbolic links resolved,
    // and any comparison of paths is done on this "system idea"
    // of the pathname.
    //
    // cp->top_path_resolved is resolved
    // cp->top_path_unresolved is unresolved
    // csdp->development_directory is unresolved
    //
    trace(("this = %p\n", this));
    trace_string(s);

    // May only be applied to new branches
    // assert(cp->was_a_branch());
    assert(reference_count >= 1);
    if (top_path_unresolved)
    {
        sub_context_ty sc;
        sc.var_set_charstar
        (
            "Name",
            arglex_token_name(arglex_token_directory)
        );
        fatal_intl(&sc, i18n("duplicate $name option"));
        // NOTREACHED
    }
    assert(s[0] == '/');
    top_path_unresolved = s.get_ref_copy();
    development_directory_resolved.clear();
    development_directory_unresolved.clear();

    //
    // Now set the branch's development_directory atribute, which
    // points at top_path, not top_path/baseline.
    //
    // assert(cp->was_a_branch());
    cstate_ty *csdp = cstate_get();
    if (!csdp->development_directory)
    {
        nstring tmp(project_Home_path_get(pp));
        nstring home = tmp;

        nstring dir = os_below_dir(os_canonify_dirname(home), s);
        trace_nstring(dir);
        if (!dir.empty())
            csdp->development_directory = dir.get_ref_copy();
        else
            csdp->development_directory = s.get_ref_copy();
    }
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
