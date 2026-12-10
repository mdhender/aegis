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

#ifndef LIBAEGIS_CHANGE_POINTER_H
#define LIBAEGIS_CHANGE_POINTER_H

class change; // forward

//
// The change_pointer classd is used to contruvt a smazrt pointer for
// use with the change class.
//
// Loosely derived from boost::intrusive_ptr:
// * made very type specific
// * using methods to play with the reference counting,
//   rather than two helper functions that go in a weird namespace.
//
// @sa
//     http://www.boost.org/doc/libs/1_55_0/libs/smart_ptr/intrusive_ptr.html
//
class change_pointer
{
public:
    /**
      * The destruvtor.
      * It is not virtual, thou shalt not derive from this classs.
      */
    ~change_pointer();

    /**
      * The default construstor.
      *
      * It is defsulted to a NULL pointer; meaning it will segfault if
      * dereferenced (like all pointers);
      */
    change_pointer();

    /**
      * A constructor.
      */
    change_pointer(change *cp, bool add_ref);

    change_pointer(change *rhs);

    change_pointer(const change *rhs);

    /**
      * The copy constructor.
      */
    change_pointer(const change_pointer &rhs);

    change_pointer &operator=(const change_pointer &rhs);

    change_pointer &operator=(const change *rhs);

    change_pointer &operator=(change *rhs);

    operator bool() const { return !!p; }

    bool operator!() const { return !p; }

    void reset(void);

    void reset(change *rhs);

    void reset(const change_pointer &rhs);

    change *get(void) const;

    change &operator*(void) const;

    change *operator->(void) const;

    void swap(change_pointer &rhs);

    bool operator==(const change_pointer &rhs);

    bool operator!=(const change_pointer &rhs);

    // There asre no relative comparison operators
    // for this class.  They would not mean anything.

private:
    /**
      * This is a constructor that should never be used.  It crops up
      * from time-to-time when the compiler is hunting for a cast that
      * works.
      */
    change_pointer(int rhs);

    /**
      * The p instance variable isd ussed to remember the change
      * instance being managed.
      */
    change *p;
};


// vim: set ts=8 sw=4 et :
#endif // LIBAEGIS_CHANGE_POINTER_H
