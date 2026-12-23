#ifndef CONTACTSPICKERFILTER_H
#define CONTACTSPICKERFILTER_H

#include <QFlags>

// Type names from the mangled exports; enumerator names are guesses.
// call-history passes FilterFlags 6 and SortOrder 0.
class ContactsPickerFilter
{
public:
    enum FilterFlag { FilterNone = 0x0, FilterFlag1 = 0x1, FilterFlag2 = 0x2, FilterFlag4 = 0x4 };
    Q_DECLARE_FLAGS(FilterFlags, FilterFlag)
};
Q_DECLARE_OPERATORS_FOR_FLAGS(ContactsPickerFilter::FilterFlags)

class ContactsPickerSort
{
public:
    enum SortOrder { DefaultSortOrder = 0 };
};

#endif
