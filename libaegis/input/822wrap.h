//
// aegis - project change supervisor
// Copyright (C) 1999, 2002, 2005, 2006, 2008, 2012, 2014 Peter Miller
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

#ifndef AEDIST_INPUT_822WRAP_H
#define AEDIST_INPUT_822WRAP_H

#include <libaegis/input.h>

/**
  * The input_822wrap class may be used to transparently join
  * continuation lines when reading rfc822 headers.
  */
class input_822wrap:
    public input
{
public:
    /**
      * The destructor.
      */
    virtual ~input_822wrap();

    /**
      * The create class method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param deeper
      *     The input source to read the rfc822 headers from.
      */
    static pointer create(const input::pointer &deeper);

protected:
    // See base class for documentation.
    nstring name(void);

    // See base class for documentation.
    off_t length(void);

    // See base class for documentation.
    void keepalive(void);

    // See base class for documentation.
    ssize_t read_inner(void *data, size_t nbytes);

    // See base class for documentation.
    off_t ftell_inner(void);

    // See base class for documentation.
    bool is_remote(void) const;

private:
    /**
      * The constructor.
      * It is private on purpose, use the the #create class method instead.
      *
      * @param deeper
      *     The input source to read the rfc822 headers from.
      */
    input_822wrap(const input::pointer &deeper);

    /**
      * The deeper instance variable is used to remember the data source
      * for this filter.
      */
    input::pointer deeper;

    /**
      * The pos instance variable is used to remember the byte position
      * withing this input stream.
      */
    off_t pos;

    /**
      * The column instance variable is used to remember the current
      * column of the cursor position.  Zero based.
      */
    int column;

    /**
      * The default constructor.  Do not use.
      */
    input_822wrap();

    /**
      * The copy constructor.  Do not use.
      */
    input_822wrap(const input_822wrap &arg);

    /**
      * The assignment operator.  Do not use.
      */
    input_822wrap &operator=(const input_822wrap &arg);
};

#endif // AEDIST_INPUT_822WRAP_H
// vim: set ts=8 sw=4 et :
