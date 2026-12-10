//
// aegis - project change supervisor
// Copyright (C) 2014 Walter Franzini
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

#ifndef AEEXPORT_MAIN_H
#define AEEXPORT_MAIN_H

#include <aeexport.h>

/**
  * The main class is used to represent
  */
class main:
    public aeexport
{
public:
    typedef aegis_shared_ptr<main> pointer;

    /**
      * The destructor.
      */
    virtual ~main();

private:
    /**
      * The default constructor.
      * It is private on purpose, use the #create class method instead.
      */
    main();

public:
    /**
      * The create class method is used to create new dynamically
      * allocated instances of this class.
      */
    static pointer create();

private:
    /**
      * The copy constructor.  Do not use.
      */
    main(const main &);

    /**
      * The assignment operator.  Do not use.
      */
    main &operator=(const main &);
};

// vim: set ts=8 sw=4 et :
#endif // AEEXPORT_MAIN_H
