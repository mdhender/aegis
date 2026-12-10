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

#include <common/mem.h>
#include <libaegis/input/svt_checkout.h>
#include <libaegis/output/file.h>
#include <libaegis/simpverstool.h>


void
simple_version_tool::checkout(const nstring &output_file_name,
    const nstring &version)
{
    output::pointer op = output_file::open(output_file_name, true);
    checkout(op, version);
}


void
simple_version_tool::checkout(const output::pointer &dest,
    const nstring &version)
{
    input::pointer src = input_svt_checkout::create(history_file_name, version);
    dest << src;
}


// vim: set ts=8 sw=4 et :
