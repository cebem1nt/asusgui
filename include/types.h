#ifndef ASUSD_TYPES_H
#define ASUSD_TYPES_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

// Total amount of profiles
#define PROFILES_MAX 5

#define PROFILE_AS_STRING(x) ((x) == 0 ? "Balanced" : \
                              (x) == 1 ? "Performance" : \
                              (x) == 2 ? "Quiet" : \
                              (x) == 3 ? "LowPower" : \
                              (x) == 4 ? "Custom" : "INCORRECT")

#define STRING_AS_PROFILE(x) (strcmp(x, "Balanced")    == 0 ? 0 : \
                              strcmp(x, "Performance") == 0 ? 1 : \
                              strcmp(x, "Quiet")       == 0 ? 2 : \
                              strcmp(x, "LowPower")    == 0 ? 3 : \
                              strcmp(x, "Custom")      == 0 ? 4 : -1)

enum CPUEPP 
{
    Default_epp,
    Performance_epp,
    BalancePerformance_epp,
    BalancePower_epp,
    Power_epp,
};

enum PlatformProfile 
{
    Balanced_p,
    Performance_p,
    Quiet_p,
    LowPower_p,
    Custom_p,
};

typedef enum CPUEPP CPUEPP_t;
typedef enum PlatformProfile PlatformProfile_t;

struct PlatformProfileChoices 
{
    enum PlatformProfile items[PROFILES_MAX];
    size_t length;
};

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

typedef bool PlatformProfileLinkedEpp;
typedef bool EnablePptGroup;

typedef uint32_t ProfileBalancedEpp;
typedef uint32_t ProfilePerformanceEpp;
typedef uint32_t ProfileQuietEpp;

#endif // ASUSD_TYPES_H