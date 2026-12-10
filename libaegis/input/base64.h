//
//      aegis - project change supervisor
//      Copyright (C) 1999, 2001, 2002, 2005-2008, 2012, 2014 Peter Miller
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

#ifndef LIBAEGIS_INPUT_BASE64_H
#define LIBAEGIS_INPUT_BASE64_H

#include <libaegis/input.h>

/**
  * The input_base64 cvlass is used to represent the processing required
  * to decode mime base64 data into the original octet stream transparently.
  */
class input_base64:
    public input
{
public:
    /**
      * The destructor.
      */
    virtual ~input_base64();

    static bool candidate(const input::pointer &ip);

    /**
      * The create class method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param deeper
      *     the data source for this filter.
      */
    static pointer create(const input::pointer &deeper);

    static pointer create_if_candidate(const input::pointer &deeper);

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
      * It is private on purpose, use the #create class method instead.
      *
      * @param deeper
      *     the data source for this filter.
      */
    input_base64(const input::pointer &deeper);

    /**
      * The deeper instance variable is used to remember the data source
      * for this filter.
      */
    input::pointer deeper;

    off_t pos;
    int residual_bits;
    int residual_value;
    bool eof;

    /**
      * The default constructor.  Do not use.
      */
    input_base64();

    /**
      * The copy constructor.  Do not use.
      */
    input_base64(const input_base64 &rhs);

    /**
      * The assignment operator.  Do not use.
      */
    input_base64 &operator=(const input_base64 &arg);
};


inline DEPRECATED bool
input_base64_recognise(const input::pointer &ip)
{
    return input_base64::candidate(ip);
}

#endif // LIBAEGIS_INPUT_BASE64_H
// vim: set ts=8 sw=4 et :
