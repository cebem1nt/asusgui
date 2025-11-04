#ifndef ASUSD_DBUS_H
#define ASUSD_DBUS_H

#include <dbus/dbus.h>

/*
 * Returns reply from asusd based on 
 * provided interface and property.
 */
DBusMessage* asusd_get(const char* interface, const char* property);

/*
 * Sets provided value to interface & property
 */
int asusd_set(const char* interface, const char* property, int value_type, void* value);

/*
 * Helper function. Takes in dbus message.
 * Sets value to *dest based on expected type.
 * Will cry to stderr if types dont match 
 */
void get_variant_value(DBusMessage* reply, int type_expected, void* dest); 

#endif // ASUSD_DBUS_H