#ifndef ASUSD_PLATFORM_H
#define ASUSD_PLATFORM_H

/* Sets available profile choices to dest */
int platform_get_profile_choices(struct PlatformProfileChoices* dest);

/*
 * Sets value of given platform's property to dest
 * Provided type can be any DBUS_TYPE
 */
int platform_get(const char* property, int type, void* dest);

/*
 * Sets provided value with givet type to provided property 
 */
int platform_set(const char* property, int value_type, void* value);


#define platform_getu(property, dest) platform_get(property, DBUS_TYPE_UINT32,  dest)
#define platform_getb(property, dest) platform_get(property, DBUS_TYPE_BOOLEAN, dest)
#define platform_gety(property, dest) platform_get(property, DBUS_TYPE_BYTE,    dest)

#endif // ASUSD_PLATFORM_H