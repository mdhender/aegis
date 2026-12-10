//
// aegis - project change supervisor
// Copyright (C) 2014 Peter Miller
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
// You should have received a copy of the GNU General Public License along
// with this program. If not, see <http://www.gnu.org/licenses/>.
//

#include <libaegis/cstate.fmtgen.h>
#include <libaegis/os.h>
#include <libaegis/output/filter/indent.h>

#include <aedist/oformat/tar.h>


oformat_tar::~oformat_tar()
{
}


oformat_tar::oformat_tar(
    const output::pointer &a_deeper
) :
    oformat(a_deeper, -1),
    tar_p(output_tar::create(a_deeper))
{
}


oformat_tar::pointer
oformat_tar::create(const output::pointer &a_deeper)
{
    return pointer(new oformat_tar(a_deeper));
}


void
oformat_tar::emit_project_name(const nstring &name)
{
    os_become_guard_orig g;
    nstring file_name = "...aegis/project";
    bool executable = false;
    output::pointer ofp =
        tar_p->child(file_name, file_name.size(), executable);
    ofp << name;
}


void
oformat_tar::emit_change_number(const nstring &number)
{
    os_become_guard_orig g;
    nstring file_name = "...aegis/change";
    bool executable = false;
    output::pointer ofp =
        tar_p->child(file_name, file_name.size(), executable);
    ofp << number;
}


void
oformat_tar::emit_change_set_meta_data(cstate_ty *value)
{
    os_become_guard_orig g;
    nstring file_name = "...aegis/meta-data.txt";
    long len = -1;
    bool executable = false;
    output::pointer op = tar_p->child(file_name, len, executable);
    op = output_filter_indent::create(op);
    cstate_write(op, value);
}


void
oformat_tar::emit_patch(const nstring &file_name, const input_pointer &value)
{
    os_become_guard_orig g;
    nstring child_name = "...aegis/patch/" + file_name;
    bool executable = false;
    output::pointer ofp =
        tar_p->child(child_name, file_name.size(), executable);
    ofp << value;
}


void
oformat_tar::emit_source(const nstring &file_name, const input_pointer &value,
    bool executable)
{
    os_become_guard_orig g;
    long len = -1;
    output::pointer op = tar_p->child(file_name, len, executable);
    op << value;
}


// vim: set ts=8 sw=4 et :
