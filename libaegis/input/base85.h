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

#ifndef LIBAEGIS_INPUT_BASE85_H
#define LIBAEGIS_INPUT_BASE85_H

#include <libaegis/input.h>

/**
  * The input_base85 cvlass is used to represent the processing required
  * to decode mime base85 data into the original octet stream transparently.
  *
  * Also known as: btoa
  */
class input_base85:
    public input
{
public:
    /**
      * The destructor.
      */
    virtual ~input_base85();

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
    input_base85(const input::pointer &deeper);

    /**
      * The deeper instance variable is used to remember the data source
      * for this filter.
      */
    input::pointer deeper;

    off_t pos;

    enum state_t
    {
        state_initial,
        state_decode,
        state_eof
    };

    state_t state;

    unsigned long acc;
    unsigned nbytes;

    bool get1(unsigned char &buf);
    bool get5(unsigned long &buf);

    void check_for_length(void);
    void check_last_line(void);
    void format_error(void) NORETURN;

    unsigned long check_xor;
    unsigned long check_sum;
    unsigned long check_rot;
    unsigned long check_tot;

    void sum(unsigned char c);

    /**
      * The default constructor.  Do not use.
      */
    input_base85();

    /**
      * The copy constructor.  Do not use.
      */
    input_base85(const input_base85 &rhs);

    /**
      * The assignment operator.  Do not use.
      */
    input_base85 &operator=(const input_base85 &arg);
};


#endif // LIBAEGIS_INPUT_BASE85_H
// vim: set ts=8 sw=4 et :
