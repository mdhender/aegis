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

#ifndef AE_AEGIS_CMD_H
#define AE_AEGIS_CMD_H

void build(void);
void change_attributes(void);
void change_directory(void);
void change_owner(void);
void clean(void);
void clone(void);
void configured(void);
void copy_file(void);
void copy_file_undo(void);
void develop_begin(void);
void develop_begin_undo(void);
void develop_end(void);
void develop_end_undo(void);
void delta_name(void);
void file_attributes(void);
void integrate_begin(void);
void integrate_begin_undo(void);
void integrate_fail(void);
void integrate_pass(void);
void move_file(void);
void move_file_undo(void);
void new_administrator(void);
void new_branch(void);
void new_branch_undo(void);
void new_change(void);
void new_change_undo(void);
void new_developer(void);
void make_transparent(void);
void make_transparent_undo(void);
void new_file(void);
void new_file_undo(void);
void new_integrator(void);
void new_project(void);
void new_release(void);
void new_reviewer(void);
void new_test(void);
void new_test_undo(void);
void project_attributes(void);
void project_alias_create(void);
void project_alias_remove(void);
void remove_administrator(void);
void remove_developer(void);
void remove_file(void);
void remove_file_undo(void);
void remove_project(void);
void remove_integrator(void);
void remove_reviewer(void);
void review_begin(void);
void review_begin_undo(void);
void review_fail(void);
void review_pass(void);
void review_pass_undo(void);
void test(void);
void merge(void);

// vim: set ts=8 sw=4 et :
#endif // AE_AEGIS_CMD_H
