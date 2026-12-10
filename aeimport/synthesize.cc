//
// aegis - project change supervisor
// Copyright (C) 2001-2008, 2011, 2012, 2014 Peter Miller
// Copyright (C) 2008 Walter Franzini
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
#include <common/uuidentifier.h>
#include <libaegis/change/branch.h>
#include <libaegis/change/file.h>
#include <libaegis/change.h>
#include <libaegis/change/verbose.h>
#include <libaegis/commit.h>
#include <libaegis/cstate.fmtgen.h>
#include <libaegis/fstate.fmtgen.h>
#include <libaegis/lock.h>
#include <libaegis/project/file.h>
#include <libaegis/project.h>
#include <libaegis/project/history.h>
#include <libaegis/sub.h>
#include <libaegis/user.h>

#include <aeimport/change_set.h>
#include <aeimport/synthesize.h>


static nstring
first_line(const nstring &s)
{
    nstring result = s.field('\n', 0).trim();
    if (result.size() > 80)
        result = result.substr(0, 80).trim();
    return result;
}


static int
extract_year(time_t t)
{
    struct tm *the_time = localtime(&t);
    return the_time->tm_year + 1900;
}


static cstate_history_ty *
change_history_fake(const change::pointer &cp, const nstring &who, time_t when)
{
    cstate_ty       *cstate_data;
    cstate_history_ty *history_data;
    cstate_history_ty **history_data_p;
    meta_type *type_p = 0;

    trace(("%s\n{\n", __PRETTY_FUNCTION__));
    trace(("cp = %p;\n{\n", cp.get()));
    assert(cp->valid());
    cstate_data = cp->cstate_get();
    assert(cstate_data->history);
    history_data_p =
        (cstate_history_ty **)
        cstate_history_list_type.list_parse(cstate_data->history, &type_p);
    assert(type_p==&cstate_history_type);
    history_data = (cstate_history_ty *)cstate_history_type.alloc();
    *history_data_p = history_data;
    history_data->when = when;
    history_data->who = who.get_ref_copy();
    trace(("return %8.8lX;\n", (long)history_data));
    trace(("}\n"));
    return history_data;
}


void
synthesize(const nstring &project_name, change_set_ty *csp)
{
    project      *pp;
    long            change_number;
    change::pointer cp;
    cstate_ty       *cstate_data;
    fstate_src_ty   *c_src_data;
    fstate_src_ty   *p_src_data;
    size_t          j;
    cstate_history_ty *history_data;

    //
    // Take some locks.
    //
    trace(("synthesize()\n{\n"));
    pp = project_alloc(project_name.get_ref());
    pp->bind_existing();
    pp->pstate_lock_prepare();
    project_history_lock_prepare(pp);
    lock_take();

    //
    // Now create a change so we can pretend we created the
    // change set just like any other change.
    //
    change_number = project_next_change_number(pp, 1);
    cp = change::create(pp, change_number);
    cp->bind_new();
    cstate_data = cp->cstate_get();

    //
    // Set change attributes.
    //
    nstring desc = csp->description.unsplit("\n");
    cstate_data->description = desc.get_ref_copy();
    cstate_data->brief_description = first_line(desc).get_ref_copy();
    cstate_data->cause = change_cause_internal_enhancement;
    cstate_data->test_exempt = true;
    cstate_data->test_baseline_exempt = true;
    cstate_data->regression_test_exempt = true;
    change_copyright_year_append(cp, extract_year(csp->when));

    //
    // add to history for change creation
    //
    cstate_data->state = cstate_state_awaiting_development;
    history_data = change_history_fake(cp, csp->who.front(), csp->when - 5);
    history_data->what = cstate_history_what_new_change;

    //
    // Add the change to the list of existing changes.
    //
    project_change_append(pp, change_number, 0);

    //
    // add to history for develop begin
    //
    cstate_data->state = cstate_state_being_developed;
    history_data = change_history_fake(cp, csp->who.front(), csp->when - 4);
    history_data->what = cstate_history_what_develop_begin;

    //
    // Add the files to the change.
    //
    nstring uuid(universal_unique_identifier());
    for (j = 0; j < csp->file.size(); ++j)
    {
        const change_set_file &csf = csp->file[j];
        trace_string(csf.filename);
        c_src_data = cp->file_new(csf.filename.get_ref());

        c_src_data->action = file_action_modify;
        switch (csf.action)
        {
        case change_set_file::action_create:
            c_src_data->action = file_action_create;
            break;

        case change_set_file::action_modify:
            c_src_data->action = file_action_modify;
            break;

        case change_set_file::action_remove:
            c_src_data->action = file_action_remove;
            break;
        }

        c_src_data->usage = file_usage_source;
        c_src_data->edit = (history_version_ty *)history_version_type.alloc();
        c_src_data->edit->revision = csf.edit.get_ref_copy();
        c_src_data->edit->uuid = uuid.get_ref_copy();
        p_src_data = pp->file_find(csf.filename, view_path_extreme);
        if (!p_src_data)
            p_src_data = pp->file_new(csf.filename.get_ref());
        p_src_data->action = file_action_create;
        switch (csf.action)
        {
        case change_set_file::action_create:
        case change_set_file::action_modify:
            break;

        case change_set_file::action_remove:
            p_src_data->action = file_action_remove;
            p_src_data->deleted_by = change_number;
            break;
        }
        p_src_data->usage = c_src_data->usage;
        if (p_src_data->edit)
            history_version_type.free(p_src_data->edit);
        else
            p_src_data->edit_origin = history_version_copy(c_src_data->edit);
        p_src_data->edit = history_version_copy(c_src_data->edit);
    }

    //
    // add to history for develop end
    //
    cstate_data->state = cstate_state_being_reviewed;
    history_data = change_history_fake(cp, csp->who.front(), csp->when - 3);
    history_data->what = cstate_history_what_develop_end;

    //
    // add to history for review pass
    //
    cstate_data->state = cstate_state_awaiting_integration;
    history_data = change_history_fake(cp, csp->who.front(), csp->when - 2);
    history_data->what = cstate_history_what_review_pass;

    //
    // add to history for integrate begin
    //
    cstate_data->state = cstate_state_being_integrated;
    history_data = change_history_fake(cp, csp->who.front(), csp->when - 1);
    history_data->what = cstate_history_what_integrate_begin;

    cstate_data->delta_number = project_next_delta_number(pp);
    cstate_data->delta_uuid = universal_unique_identifier();

    //
    // add to history for integrate pass
    //
    cstate_data->state = cstate_state_completed;
    cstate_data->uuid = uuid.get_ref_copy();
    history_data = change_history_fake(cp, csp->who.front(), csp->when);
    history_data->what = cstate_history_what_integrate_pass;

    //
    // add to project history
    //
    project_history_new
    (
        pp,
        cstate_data->delta_number,
        change_number,
        cstate_data->uuid,
        history_data->when,
        false
    );
    for (j = 0; j < csp->tag.size(); ++j)
    {
        project_history_delta_name_add
        (
            pp,
            cstate_data->delta_number,
            csp->tag[j].get_ref()
        );
    }

    //
    // merge copyright years
    //
    project_copyright_years_merge(pp, cp);

    //
    // Write stuff back out.
    //
    cp->cstate_write();
    pp->pstate_write();
    commit();
    lock_release();

    //
    // Release resources.
    //
    change_verbose_new_change_complete(cp);
    pp->free();
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
