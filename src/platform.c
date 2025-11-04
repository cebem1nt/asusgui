#include <dbus/dbus.h>

#include "../include/dbus.h"
#include "../include/types.h"

int platform_get(const char* property, int type, void* dest)
{
    DBusMessage* reply;
    reply = asusd_get("xyz.ljones.Platform", property);

    if (reply) 
    {
        get_variant_value(reply, type, dest);
        dbus_message_unref(reply);
        return 0;
    }

    return 1;
}


int platform_set(const char* property, int value_type, void* value)
{
    DBusMessage* reply;
    asusd_set("xyz.ljones.Platform", property, value_type, value);

    return 0;
}

int platform_get_profile_choices(struct PlatformProfileChoices* dest) 
{
    DBusMessageIter reply_itr;
    DBusMessageIter variant_itr;
    DBusMessageIter arr_itr;
    DBusMessage* reply;

    reply = asusd_get("xyz.ljones.Platform", "PlatformProfileChoices");
  
    if (!reply) return 1;

    dbus_message_iter_init(reply, &reply_itr);
    dbus_message_iter_recurse(&reply_itr, &variant_itr);
    dbus_message_iter_recurse(&variant_itr, &arr_itr);
    int i = 0;

    while (dbus_message_iter_get_arg_type(&arr_itr) == DBUS_TYPE_UINT32) 
    {
        uint32_t value;
        dbus_message_iter_get_basic(&arr_itr, &value);
        dest->items[i] = value;
        dbus_message_iter_next(&arr_itr);
        i++;
    }

    dbus_message_unref(reply);
    dest->length = i;
    return 0;
}