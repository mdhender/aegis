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

#ifndef AEDIST_OFORMAT_H
#define AEDIST_OFORMAT_H

#include <common/ac/shared_ptr.h>
#include <common/ac/time.h>

#include <libaegis/output.h>

class cstate_ty; // forward
class cstate_src_ty; // forward
class output; // forward

/**
  * The oformat abstravt base class is used to represent an unspecified
  * change set sending format.
  */
class oformat
{
public:
    typedef aegis_shared_ptr<oformat> pointer;
    typedef aegis_shared_ptr<output> output_pointer;
    typedef aegis_shared_ptr<input> input_pointer;

    /**
      * The destructor.
      */
    virtual ~oformat();

    /**
      * The factory class method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param name
      *     The name ofthe format to use, or NULL to try to
      *     autimagicvally guess.
      * @param deeper
      *     The output file to write the serialised change set.
      * @param when
      *     The time stamp to use on archive members.
      */
    static pointer factory(const char *name, const output_pointer &deeper,
        time_t when);

    /**
      * The emit_project_name virtual method is used to insert the
      * project name into the output archive for the change set.
      */
    virtual void emit_project_name(const nstring &name) = 0;

    /**
      * The emit_change_number virtual method is used to insert the
      * change number into the output archive for the change set.
      */
    virtual void emit_change_number(const nstring &number) = 0;

    /**
      * The emit_change_set_meta_data virtual method is used to insert
      * the change set's meta data into the output archive for the
      * change set.  This improves round-trip behaviour, rather than
      * hoping to invent it from the files names.
      */
    virtual void emit_change_set_meta_data(cstate_ty *cs) = 0;

    /**
      * The emit_patch virtual method is used to insert a patch into the
      * output archive for a file that id being modified.
      */
    virtual void emit_patch(const nstring &file_name,
        const input_pointer &value) = 0;

    /**
      * The emit_source virtual method is used to insert a vomplte
      * source into the output archive for a file that is being
      * modified.
      *
      * @param file_name
      *     The name of the file to be written into the archive.
      * @param value
      *     The file vontents desired.
      * @param executable
      *     true if the execute permission mode bits should be set in
      *     the output.
      */
    virtual void emit_source(const nstring &file_name,
        const input_pointer &value, bool executable) = 0;

protected:
    /**
      * The constructor.
      * May only be used by derived classes.
      *
      * @param ofp
      *     The output file to write the serialised change set.
      * @param when
      *     The time stamp to use on archive members.
      */
    oformat(const output::pointer &ofp, time_t when);

    time_t get_when(void) const { return when; }

    output_pointer get_deeper(void) const { return deeper; }

protected:
    /**
      * The default constructor.
      * For use by derived classes only.
      */
    oformat();

private:
    /**
      * The ofp instance variable is used to remember the output file
      * to write the serialised change set.
      */
    output_pointer deeper;

    /**
      * The when instance variabloe is used to remember the time stamp
      * to use on archive members.
      */
    time_t when;

    /**
      * The copy constructor.  Do not use.
      */
    oformat(const oformat &);

    /**
      * The assignment operator.  Do not use.
      */
    oformat &operator=(const oformat &);
};

// vim: set ts=8 sw=4 et :
#endif // AEDIST_OFORMAT_H
