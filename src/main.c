#include <glib-object.h>
#include <dbus/dbus-protocol.h>
#include <gtk/gtk.h>
#include <glib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../include/types.h"
#include "../include/platform.h"

struct UserProfile
{
    struct PlatformProfileChoices pp_choices;
    enum PlatformProfile pp_current;
    enum PlatformProfile pp_ac;
    enum PlatformProfile pp_bat;
    uint8_t charge_end_threshold;
	int change_pp_ac;
    int change_pp_bat; // If i use bool for it, it causes segfaults, hell why???
};

struct UserProfile profile = {0};
struct UserProfile new_profile = {0};

void init_user_profile() 
{
    platform_get_profile_choices(&profile.pp_choices);

    platform_getu("PlatformProfile",                &profile.pp_current);
    platform_getb("ChangePlatformProfileOnAc",      &profile.change_pp_ac);
    platform_getb("ChangePlatformProfileOnBattery", &profile.change_pp_bat);
    platform_gety("ChargeControlEndThreshold",      &profile.charge_end_threshold);
    platform_getu("PlatformProfileOnAc",            &profile.pp_ac);
    platform_getu("PlatformProfileOnBattery",       &profile.pp_bat);
}

void on_profile_cbt_change(GtkComboBox* cb, void* cb_id) 
{
    const char* active_id;
    const char* combo_box_id;
	uint32_t selected_profile;

	active_id = gtk_combo_box_get_active_id(cb);
	combo_box_id = (const char*) cb_id;

	selected_profile = STRING_AS_PROFILE(active_id);

	if (selected_profile == -1) {
		g_printerr("on_profile_cbt_change: CRITICAL: How the hell is it -1?");
	}

    if (strcmp(cb_id, "power-profile-curr") == 0) {
        platform_set("PlatformProfile", DBUS_TYPE_UINT32, &selected_profile);
    }
}

void ui_page_profiles_setup(GtkBuilder* b)
{
    GtkComboBox* cb;
    char* power_profile_cbt_ids[3] = {"power-profile-curr", "power-profile-bat", "power-profile-ac"};
    char* cbt_id;

    for (int i = 0; i < 3; i++) 
    {
        cbt_id = power_profile_cbt_ids[i];
        cb = GTK_COMBO_BOX(gtk_builder_get_object(b, cbt_id));

        uint32_t active_profile_id;
        
        switch (i) {
            case 0: 
                active_profile_id = profile.pp_current;
                break;
            case 1: 
                active_profile_id = profile.pp_bat;
            	break;
			case 2:
                active_profile_id = profile.pp_ac;
                break;
        }

        for (int i = 0; i < profile.pp_choices.length; i++) 
        {
            const char* profile_name;
            uint32_t profile_id;

            profile_id = profile.pp_choices.items[i];
            profile_name = PROFILE_AS_STRING(profile_id);

            gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(cb), profile_name, profile_name);
        }

        gtk_combo_box_set_active_id(cb, PROFILE_AS_STRING(active_profile_id));
        g_signal_connect(cb, "changed", G_CALLBACK(on_profile_cbt_change), cbt_id);
    }
}

int main(int argc, char** argv) 
{ 
    GtkBuilder* builder;
    GObject* window;

    gtk_init(&argc, &argv);

    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "interface.ui", NULL);

    window = gtk_builder_get_object(builder, "asusgui");
    g_signal_connect(window, "destroy", G_CALLBACK (gtk_main_quit), NULL);
    init_user_profile();
    ui_page_profiles_setup(builder);

    gtk_builder_connect_signals(builder, NULL);
    gtk_main();

    g_object_unref(builder);
    return 0;
}