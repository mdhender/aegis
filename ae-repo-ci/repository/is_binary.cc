//
// aegis - project change supervisor
// Copyright (C) 2006, 2008, 2014 Peter Miller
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

#include <libaegis/input/file.h>

#include <ae-repo-ci/repository.h>


bool
repository::is_binary(const nstring &path)
{
    input::pointer ip = input_file::open(path);
    for (;;)
    {
        int c = ip->getch();
        if (c < 0)
            return false;
        if (c == 0)
            return true;
    }
}


// vim: set ts=8 sw=4 et :
