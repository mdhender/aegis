//
// aegis - project change supervisor
// Copyright (C) 2013 Peter Miller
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

#include <common/ac/stddef.h>
#include <vector>

#include <common/nstring.h>
#include <libaegis/arglex2.h>

#include <ae/aegis_cmd.h>
#include <ae/exe.h>
#include <ae/usage.h>


static void
aegis_exe(const char *arg)
{
    exe("aegis", arg);
}


static void
aegis_exe(int token)
{
    aegis_exe(arglex_token_name(token));
}


static void
aegis_exe(const char *arg1, const char *arg2)
{
    exe("aegis", arg1, arg2);
}


static void
aegis_exe(int token1, int token2)
{
    aegis_exe(arglex_token_name(token1), arglex_token_name(token2));
}


void
build(void)
{
    aegis_exe(arglex_token_build);
}


void
change_attributes(void)
{
    aegis_exe(arglex_token_change_attributes);
}


void
change_directory(void)
{
    aegis_exe(arglex_token_change_directory);
}


void
change_owner(void)
{
    aegis_exe(arglex_token_change_owner);
}


void
clean(void)
{
    aegis_exe(arglex_token_clean);
}


void
clone(void)
{
    aegis_exe(arglex_token_clone);
}


void
configured(void)
{
    aegis_exe(arglex_token_configured);
}


void
copy_file(void)
{
    aegis_exe(arglex_token_copy_file);
}


void
copy_file_undo(void)
{
    aegis_exe(arglex_token_copy_file_undo);
}


void
develop_begin(void)
{
    aegis_exe(arglex_token_develop_begin);
}


void
develop_begin_undo(void)
{
    aegis_exe(arglex_token_develop_begin_undo);
}


void
develop_end(void)
{
    aegis_exe(arglex_token_develop_end);
}


void
develop_end_undo(void)
{
    aegis_exe(arglex_token_develop_end_undo);
}


void
delta_name(void)
{
    aegis_exe(arglex_token_delta_name);
}


void
file_attributes(void)
{
    aegis_exe(arglex_token_file_attributes);
}


void
integrate_begin(void)
{
    aegis_exe(arglex_token_integrate_begin);
}


void
integrate_begin_undo(void)
{
    aegis_exe(arglex_token_integrate_begin_undo);
}


void
integrate_fail(void)
{
    aegis_exe(arglex_token_integrate_fail);
}


void
integrate_pass(void)
{
    aegis_exe(arglex_token_integrate_pass);
}


void
move_file(void)
{
    aegis_exe(arglex_token_move_file);
}


void
move_file_undo(void)
{
    aegis_exe(arglex_token_move_file_undo);
}


void
new_administrator(void)
{
    aegis_exe(arglex_token_new_administrator);
}


void
new_branch(void)
{
    aegis_exe(arglex_token_new_branch);
}


void
new_branch_undo(void)
{
    aegis_exe(arglex_token_new_branch_undo);
}


void
new_change(void)
{
    aegis_exe(arglex_token_new_change);
}


void
new_change_undo(void)
{
    aegis_exe(arglex_token_new_change_undo);
}


void
new_developer(void)
{
    aegis_exe(arglex_token_new_developer);
}


void
make_transparent(void)
{
    aegis_exe(arglex_token_make_transparent);
}


void
make_transparent_undo(void)
{
    aegis_exe(arglex_token_make_transparent_undo);
}


void
new_file(void)
{
    aegis_exe(arglex_token_new_file);
}


void
new_file_undo(void)
{
    aegis_exe(arglex_token_new_file_undo);
}


void
new_integrator(void)
{
    aegis_exe(arglex_token_new_integrator);
}


void
new_project(void)
{
    aegis_exe(arglex_token_new_project);
}


void
new_release(void)
{
    aegis_exe(arglex_token_new_release);
}


void
new_reviewer(void)
{
    aegis_exe(arglex_token_new_reviewer);
}


void
new_test(void)
{
    aegis_exe(arglex_token_new_test);
}


void
new_test_undo(void)
{
    aegis_exe(arglex_token_new_test_undo);
}


void
project_attributes(void)
{
    aegis_exe(arglex_token_project_attributes);
}


void
project_alias_create(void)
{
    aegis_exe(arglex_token_project_alias_create);
}


void
project_alias_remove(void)
{
    aegis_exe(arglex_token_project_alias_remove);
}


void
remove_administrator(void)
{
    aegis_exe(arglex_token_remove_administrator);
}


void
remove_developer(void)
{
    aegis_exe(arglex_token_remove_developer);
}


void
remove_file(void)
{
    aegis_exe(arglex_token_remove_file);
}


void
remove_file_undo(void)
{
    aegis_exe(arglex_token_remove_file_undo);
}


void
remove_project(void)
{
    aegis_exe(arglex_token_remove_project);
}


void
remove_integrator(void)
{
    aegis_exe(arglex_token_remove_integrator);
}


void
remove_reviewer(void)
{
    aegis_exe(arglex_token_remove_reviewer);
}


void
review_begin(void)
{
    aegis_exe(arglex_token_review_begin);
}


void
review_begin_undo(void)
{
    aegis_exe(arglex_token_review_begin_undo);
}


void
review_fail(void)
{
    aegis_exe(arglex_token_review_fail);
}


void
review_pass(void)
{
    aegis_exe(arglex_token_review_pass);
}


void
review_pass_undo(void)
{
    aegis_exe(arglex_token_review_pass_undo);
}


void
test(void)
{
    aegis_exe(arglex_token_test);
}


void
merge(void)
{
    aegis_exe(arglex_token_difference, arglex_token_merge_only);
}


// vim: set ts=8 sw=4 et :
