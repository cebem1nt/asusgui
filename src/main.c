#include <dbus/dbus-protocol.h>
#include <gtk/gtk.h>
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "../include/types.h"
#include "../include/platform.h"
#include "glib-object.h"

#define IS(a, b) (strcmp(a, b) == 0)

char* pp_combo_box_id[] = {
    "power-profile-current", 
    "power-profile-battery", 
    "power-profile-ac"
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

    new_profile = profile;
}

void on_profile_cbt_change(GtkComboBox* cb, void* cb_id) 
{
    const char* active_id;
	int selected_profile;

	active_id = gtk_combo_box_get_active_id(cb);
	selected_profile = STRING_AS_PROFILE(active_id);

    assert(selected_profile != -1);

    if (IS(cb_id, "power-profile-curr")) {
        new_profile.pp_current = selected_profile;
    } 
    else if (IS(cb_id, "power-profile-battery")) {
        new_profile.pp_bat = selected_profile;
    } 
    else if (IS(cb_id, "power-profile-ac")) {
        new_profile.pp_ac = selected_profile;
    }
}

void on_change_profile_ac_tb(GtkToggleButton* tb) 
{
    bool active = gtk_toggle_button_get_active(tb);
    printf("State ac: %i\n", active);
}

void on_change_profile_bat_tb(GtkToggleButton* tb) 
{
    bool active = gtk_toggle_button_get_active(tb);
    printf("State bat: %i\n", active);
}

void ui_system_page_setup(GtkBuilder* b)
{
    GtkComboBox* cb;
    char* cbt_id;

    for (int i = 0; i < 3; i++) 
    {
        cbt_id = pp_combo_box_id[i];
        cb = GTK_COMBO_BOX(gtk_builder_get_object(b, cbt_id));

        int active_profile_id;
        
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

        for (size_t i = 0; i < profile.pp_choices.length; i++) 
        {
            char* profile_name;
            int profile_id;

            profile_id = profile.pp_choices.items[i];
            profile_name = PROFILE_AS_STRING(profile_id);

            gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(cb), profile_name, profile_name);
        }

        gtk_combo_box_set_active_id(cb, PROFILE_AS_STRING(active_profile_id));
        g_signal_connect(cb, "changed", G_CALLBACK(on_profile_cbt_change), cbt_id);
    }

    GtkToggleButton* change_on_bat_tb,
                   * change_on_ac_tb;


    change_on_bat_tb = GTK_TOGGLE_BUTTON(gtk_builder_get_object(b, "change-on-battery"));
    change_on_ac_tb = GTK_TOGGLE_BUTTON(gtk_builder_get_object(b, "change-on-ac"));

    gtk_toggle_button_set_active(change_on_bat_tb, profile.change_pp_bat);
    gtk_toggle_button_set_active(change_on_ac_tb, profile.change_pp_ac);

    g_signal_connect(change_on_bat_tb, "toggled", G_CALLBACK(on_change_profile_bat_tb), NULL);
    g_signal_connect(change_on_ac_tb, "toggled", G_CALLBACK(on_change_profile_ac_tb), NULL);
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
    ui_system_page_setup(builder);

    gtk_builder_connect_signals(builder, NULL);
    gtk_main();

    g_object_unref(builder);
    return 0;
}