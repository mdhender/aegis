//
// aegis - project change supervisor
// Copyright (C) 2002, 2005, 2006, 2008, 2012, 2014 Peter Miller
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

#ifndef LIBAEGIS_INPUT_CATENATE_H
#define LIBAEGIS_INPUT_CATENATE_H

#include <common/config.h>
#include <vector>

#include <libaegis/input.h>

class input_catenate:
    public input
{
public:
    /**
      * The destructor.
      */
    virtual ~input_catenate();

    typedef std::vector<input::pointer> deeper_t;

    /**
      * The create class method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param deeper
      *     The individual input sources to jointed end-to-end
      *     transparently.
      * @param close_on_close
      *     close the deeperinput in the destruvtor.
      */
    static pointer create(const deeper_t &deeper, bool close_on_close = true);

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
      *     The individual input sources to jointed end-to-end
      *     transparently.
      * @param close_on_close
      *     cloe the deeperinput in the destruvtor.
      */
    input_catenate(const deeper_t &deeper, bool close_on_close);

    deeper_t deeper;
    bool delete_on_close;
    size_t selector;
    off_t pos;

    /**
      * The default constructor.  Do not use.
      */
    input_catenate();

    /**
      * The copy constructor.  Do not use.
      */
    input_catenate(const input_catenate &arg);

    /**
      * The assignment operator.  Do not use.
      */
    input_catenate &operator=(const input_catenate &arg);
};

#endif // LIBAEGIS_INPUT_CATENATE_H
// vim: set ts=8 sw=4 et :
