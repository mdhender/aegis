//
// aegis - project change supervisor
// Copyright (C) 2013, 2014 Peter Miller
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

#ifndef AEGOURCE_CHANGE_FUNCTOR_GOURCE_H
#define AEGOURCE_CHANGE_FUNCTOR_GOURCE_H

#include <libaegis/change/functor.h>

class project; // forward

/**
  * The change_functor_gource class is used to represent
  * the processing required to emit gource-formatted log information.
  * See http://code.google.com/p/gource/ for more information
  */
class change_functor_gource:
    public change_functor
{
public:
    /**
      * The destructor.
      */
    virtual ~change_functor_gource();

    /**
      * The default constructor.
      */
    change_functor_gource();

protected:
    // See base class for documentation.
    void operator()(const change::pointer &cp);

private:
    /**
      * The copy constructor.  Do not use.
      */
    change_functor_gource(const change_functor_gource &);

    /**
      * The assignment operator.  Do not use.
      */
    change_functor_gource &operator=(const change_functor_gource &);
};

// vim: set ts=8 sw=4 et :
#endif // AEGOURCE_CHANGE_FUNCTOR_GOURCE_H
