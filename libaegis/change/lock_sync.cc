//
//      aegis - project change supervisor
//      Copyright (C) 1999, 2004-2008, 2012, 2014 Peter Miller
//      Copyright (C) 2007, 2008 Walter Franzini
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

#include <common/str_list.h>
#include <common/symtab.h>
#include <libaegis/change.h>
#include <libaegis/change/lock_sync.h>
#include <libaegis/lock.h>


void
change::lock_sync(void)
{
    if (lock_magic != ::lock_magic())
        lock_sync_forced();
}


void
change::lock_sync_forced(void)
{
    lock_magic = ::lock_magic();

    if (cstate_data && !cstate_is_a_new_file)
    {
        cstate_type.free(cstate_data);
        cstate_data = 0;
    }
    if (fstate_data && !fstate_is_a_new_file)
    {
        fstate_type.free(fstate_data);
        fstate_data = 0;
    }
    if (fstate_stp)
    {
        delete fstate_stp;
        fstate_stp = 0;
    }
    if (fstate_uuid_stp)
    {
        delete fstate_uuid_stp;
        fstate_uuid_stp = 0;
    }
    if (pfstate_data)
    {
        fstate_type.free(pfstate_data);
        pfstate_data = 0;
    }
    if (pfstate_stp)
    {
        delete pfstate_stp;
        pfstate_stp = 0;
    }
    if (pfstate_uuid_stp)
    {
        delete pfstate_uuid_stp;
        pfstate_uuid_stp = 0;
    }

    for (size_t j = 0; j < view_path_MAX; ++j)
    {
        if (file_list[j])
        {
            delete file_list[j];
            file_list[j] = 0;
        }
    }
}


// vim: set ts=8 sw=4 et :
