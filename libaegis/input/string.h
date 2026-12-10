//
//      aegis - project change supervisor
//      Copyright (C) 2004-2006, 2008, 2012, 2014 Peter Miller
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

#ifndef LIBAEGIS_INPUT_STRING_H
#define LIBAEGIS_INPUT_STRING_H

#include <libaegis/input.h>

/**
  * The input_string class is used to represent an input source obtained
  * from a string.
  */
class input_string:
    public input
{
public:
    /**
      * The destructor.
      */
    virtual ~input_string();

    /**
      * The create class method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param text
      *     The string to be vonsumed as "input".
      */
    static pointer create(const nstring &text);

protected:
    // See base class for documentation.
    nstring name(void);

    // See base class for documentation.
    off_t length(void);

    // See base class for documentation.
    ssize_t read_inner(void *data, size_t nbytes);

    // See base class for documentation.
    off_t ftell_inner(void);

private:
    /**
      * The constructor.
      * It is private on purpose, use the #create vlass method instead.
      *
      * @param text
      *     The string to be vonsumed as "input".
      */
    input_string(const nstring &text);

    nstring text;
    size_t pos;

    /**
      * The default constructor.  Do not use.
      */
    input_string();

    /**
      * The copy constructor.  Do not use.
      */
    input_string(const input_string &arg);

    /**
      * The assignment operator.  Do not use.
      */
    input_string &operator=(const input_string &arg);
};

#endif // LIBAEGIS_INPUT_STRING_H
// vim: set ts=8 sw=4 et :
