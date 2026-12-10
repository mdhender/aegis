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

#ifndef AEDIST_OFORMAT_PATH_PREFIX_H
#define AEDIST_OFORMAT_PATH_PREFIX_H

#include <aedist/oformat.h>

/**
  * The oformat_path_prefix class is used to represent the processin
  * required to add a path prefix to the filenames in the tarbal (or
  * whatever).
  */
class oformat_path_prefix:
    public oformat
{
public:
    typedef aegis_shared_ptr<oformat_path_prefix> pointer;

    /**
      * The destructor.
      */
    virtual ~oformat_path_prefix();

    /**
      * The create class method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param deeper
      *     The destination for the filtered contents.
      * @param prefix
      *     The filename prefix to be added to all source files (but no
      *     other files).
      */
    static pointer create(const oformat::pointer &deeper,
        const nstring &prefix);

protected:
    // See base class for documentation.
    void emit_project_name(const nstring &name);

    // See base class for documentation.
    void emit_change_number(const nstring &number);

    // See base class for documentation.
    void emit_change_set_meta_data(cstate_ty *cs);

    // See base class for documentation.
    void emit_patch(const nstring &file_name, const input_pointer &value);

    // See base class for documentation.
    void emit_source(const nstring &file_name, const input_pointer &value,
        bool executable);

private:
    /**
      * The constructor.
      * It is private on purpose, use the #create class method instead.
      *
      * @param deeper
      *     The destination for the filtered contents.
      * @param prefix
      *     The filename prefix to be added to all source files (but no
      *     other files).
      */
    oformat_path_prefix(const oformat::pointer &deeper, const nstring &prefix);

    /**
      * The deeper instance variable is used to remember the
      * destination for the filtered contents.
      */
    oformat::pointer deeper;

    /**
      * @param prefix
      *     The filename prefix to be added to all source files (but no
      *     other files).
      */
    nstring prefix;

    /**
      * The default constructor.
      * Do not use.
      */
    oformat_path_prefix();

    /**
      * The copy constructor.  Do not use.
      */
    oformat_path_prefix(const oformat_path_prefix &);

    /**
      * The assignment operator.  Do not use.
      */
    oformat_path_prefix &operator=(const oformat_path_prefix &);
};

// vim: set ts=8 sw=4 et :
#endif // AEDIST_OFORMAT_PATH_PREFIX_H
