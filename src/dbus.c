#include <dbus/dbus-protocol.h>
#include <dbus/dbus-shared.h>
#include <dbus/dbus.h>
#include <glib.h>

DBusConnection* connection = NULL;

static int connection_init() 
{
    DBusError err;
    dbus_error_init(&err);
    connection = dbus_bus_get(DBUS_BUS_SYSTEM, &err);

    if (dbus_error_is_set(&err)) 
    {
        g_printerr("dbus_init: ERR - Could not establish dbus connection, why?\n");
        g_printerr("dbus error message: %s", err.message);
        dbus_error_free(&err);
        return 1;
    }

    return 0;
}

DBusMessage* asusd_get(const char* interface, const char* property) 
{
    DBusMessage* msg;
    DBusMessage* reply;
    DBusError err;

    if (!connection) {
        connection_init();
    }

    msg = dbus_message_new_method_call(
        "xyz.ljones.Asusd", 
        "/xyz/ljones",
        "org.freedesktop.DBus.Properties",
        "Get"
    );

    dbus_error_init(&err);
    dbus_message_append_args(msg, DBUS_TYPE_STRING, &interface,
                                  DBUS_TYPE_STRING, &property, DBUS_TYPE_INVALID);

    reply = dbus_connection_send_with_reply_and_block(connection, msg, -1, &err);
    dbus_message_unref(msg);

    if (dbus_error_is_set(&err)) 
    {
        g_printerr("asusd_message: ERR - sending message to asusd\n");
        g_printerr("%s\n", err.message);
        dbus_error_free(&err);
        return NULL;
    }

    return reply;
}

int asusd_set(const char* interface, const char* property, int value_type, void* value)
{
    DBusMessage* msg;
    DBusMessage* reply;
    DBusError err;
    DBusMessageIter args, variant;

    if (!connection) {
        connection_init();
    }

    // Initialize the errors
    dbus_error_init(&err);
    msg = dbus_message_new_method_call(
        "xyz.ljones.Asusd",
        "/xyz/ljones",
        "org.freedesktop.DBus.Properties",
        "Set"
    );

    dbus_message_iter_init_append(msg, &args);

    dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &interface);
    dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &property);

    dbus_message_iter_open_container(&args, DBUS_TYPE_VARIANT, (char*)&value_type, &variant);
    dbus_message_iter_append_basic(&variant, value_type, value);
    dbus_message_iter_close_container(&args, &variant);

    reply = dbus_connection_send_with_reply_and_block(connection, msg, -1, &err);
    if (dbus_error_is_set(&err)) 
    {
        g_printerr("asusd_message: ERR - error when getting reply, who offended you?\n");
        g_printerr("error message: %s", err.message);
        dbus_error_free(&err);
    }

    dbus_message_unref(msg);
    if (reply) {
        dbus_message_unref(reply);
    }

    return 0;
}

void get_variant_value(DBusMessage* reply, int type_expected, void* dest) 
{
    DBusMessageIter itr;
    DBusMessageIter variant_itr;
  
    dbus_message_iter_init(reply, &itr);
    dbus_message_iter_recurse(&itr, &variant_itr);
    
    int arg_type = dbus_message_iter_get_arg_type(&variant_itr);

    if (arg_type == type_expected) {
        dbus_message_iter_get_basic(&variant_itr, dest);
    } 
    else {
        g_printerr("variant_get_value: ERR - '%c' expected, but got '%c'", type_expected, arg_type);
    }
}