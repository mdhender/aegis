#!/bin/sh
#
here=`pwd`
if test $? -ne 0 ; then exit 2; fi

bin=$here/${1-.}/bin

no_result()
{
        echo NO RESULT 1>&2
        cd $here
        rm -rf $tmp
        exit 2
}
fail()
{
        echo FAILED 1>&2
        cd $here
        rm -rf $tmp
        exit 1
}
pass()
{
        cd $here
        rm -rf $tmp
        exit 0
}
trap "no_result" 1 2 3 15

tmp=/tmp/$$
mkdir $tmp
if test $? -ne 0 ; then no_result; fi

cd $tmp
if test $? -ne 0 ; then no_result; fi

cat > test.in << 'end'
5.3 ^ 0
4 ^ 0.5
27 ^ (1/3)
end
if test $? -ne 0 ; then no_result; fi

cat > test.ok << 'end'
1
2
3
end
if test $? -ne 0 ; then no_result; fi

$bin/calc test.in < /dev/null > test.out 2>&1
if test $? -ne 0 ; then fail; fi

diff test.ok test.out
if test $? -ne 0 ; then fail; fi

$bin/calc test.in test.out.2 < /dev/null
if test $? -ne 0 ; then fail; fi

diff test.ok test.out.2
if test $? -ne 0 ; then fail; fi

# it probably worked
pass
