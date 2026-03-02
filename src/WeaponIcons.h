#pragma once

#include <string>

namespace WeaponIcons {
    // Mapping for csgo_icons.ttf
    // Based on common cheat mappings
    
    constexpr const char* DEAGLE = "A";
    constexpr const char* ELITE = "B";
    constexpr const char* FIVESEVEN = "C";
    constexpr const char* GLOCK = "D";
    constexpr const char* AK47 = "W";
    constexpr const char* AUG = "U";
    constexpr const char* AWP = "Z";
    constexpr const char* FAMAS = "R";
    constexpr const char* G3SG1 = "X";
    constexpr const char* GALILAR = "Q";
    constexpr const char* M249 = "g";
    constexpr const char* M4A1 = "S";
    constexpr const char* MAC10 = "K";
    constexpr const char* P90 = "P";
    constexpr const char* MP5SD = "x";
    constexpr const char* UMP45 = "L";
    constexpr const char* XM1014 = "b";
    constexpr const char* BIZON = "M";
    constexpr const char* MAG7 = "d";
    constexpr const char* NEGEV = "f";
    constexpr const char* SAWEDOFF = "c";
    constexpr const char* TEC9 = "H";
    constexpr const char* TASER = "h";
    constexpr const char* HKP2000 = "E";
    constexpr const char* MP7 = "N";
    constexpr const char* MP9 = "O";
    constexpr const char* NOVA = "e";
    constexpr const char* P250 = "F";
    constexpr const char* SCAR20 = "Y";
    constexpr const char* SG556 = "V";
    constexpr const char* SSG08 = "a";
    constexpr const char* KNIFE = "]";
    constexpr const char* FLASHBANG = "i";
    constexpr const char* HEGRENADE = "j";
    constexpr const char* SMOKEGRENADE = "k";
    constexpr const char* MOLOTOV = "l";
    constexpr const char* DECOY = "m";
    constexpr const char* INCGENADE = "n";
    constexpr const char* C4 = "o";
    constexpr const char* CZ75A = "I";
    constexpr const char* REVOLVER = "J";
    constexpr const char* USP_SILENCER = "G";
    constexpr const char* M4A1_SILENCER = "T";
    constexpr const char* KNIFE_T = "[";
    constexpr const char* KNIFE_BAYONET = "1";
    constexpr const char* KNIFE_FLIP = "2";
    constexpr const char* KNIFE_GUT = "3";
    constexpr const char* KNIFE_KARAMBIT = "4";
    constexpr const char* KNIFE_M9_BAYONET = "5";
    constexpr const char* KNIFE_TACTICAL = "6";
    constexpr const char* KNIFE_FALCHION = "0";
    constexpr const char* KNIFE_SURVIVAL_BOWIE = "7";
    constexpr const char* KNIFE_BUTTERFLY = "8";
    constexpr const char* KNIFE_PUSH = "9";
    constexpr const char* KNIFE_URSUS = "10";
    constexpr const char* KNIFE_GYPSY_JACKKNIFE = "11";
    constexpr const char* KNIFE_STILETTO = "12";
    constexpr const char* KNIFE_WIDOWMAKER = "13";

    inline const char* GetName(int weaponID) {
        switch (weaponID) {
            case 1: return "DEAGLE";
            case 2: return "ELITE";
            case 3: return "FIVESEVEN";
            case 4: return "GLOCK";
            case 7: return "AK-47";
            case 8: return "AUG";
            case 9: return "AWP";
            case 10: return "FAMAS";
            case 11: return "G3SG1";
            case 13: return "GALIL";
            case 14: return "M249";
            case 16: return "M4A4";
            case 17: return "MAC-10";
            case 19: return "P90";
            case 23: return "MP5-SD";
            case 24: return "UMP-45";
            case 25: return "XM1014";
            case 26: return "PP-BIZON";
            case 27: return "MAG-7";
            case 28: return "NEGEV";
            case 29: return "SAWED-OFF";
            case 30: return "TEC-9";
            case 31: return "ZEUS";
            case 32: return "P2000";
            case 33: return "MP7";
            case 34: return "MP9";
            case 35: return "NOVA";
            case 36: return "P250";
            case 38: return "SCAR-20";
            case 39: return "SG 553";
            case 40: return "SSG 08";
            case 42: return "KNIFE";
            case 43: return "FLASHBANG";
            case 44: return "HE GRENADE";
            case 45: return "SMOKE";
            case 46: return "MOLOTOV";
            case 47: return "DECOY";
            case 48: return "INCENDIARY";
            case 49: return "C4";
            case 59: return "KNIFE";
            case 60: return "M4A1-S";
            case 61: return "USP-S";
            case 63: return "CZ75-A";
            case 64: return "R8 REVOLVER";
            default: {
                if (weaponID >= 500) return "KNIFE";
                return "WEAPON";
            }
        }
    }

    inline const char* GetIcon(int weaponID) {
        switch (weaponID) {
            case 1: return DEAGLE;
            case 2: return ELITE;
            case 3: return FIVESEVEN;
            case 4: return GLOCK;
            case 7: return AK47;
            case 8: return AUG;
            case 9: return AWP;
            case 10: return FAMAS;
            case 11: return G3SG1;
            case 13: return GALILAR;
            case 14: return M249;
            case 16: return M4A1;
            case 17: return MAC10;
            case 19: return P90;
            case 23: return MP5SD;
            case 24: return UMP45;
            case 25: return XM1014;
            case 26: return BIZON;
            case 27: return MAG7;
            case 28: return NEGEV;
            case 29: return SAWEDOFF;
            case 30: return TEC9;
            case 31: return TASER;
            case 32: return HKP2000;
            case 33: return MP7;
            case 34: return MP9;
            case 35: return NOVA;
            case 36: return P250;
            case 38: return SCAR20;
            case 39: return SG556;
            case 40: return SSG08;
            case 42: return KNIFE;
            case 43: return FLASHBANG;
            case 44: return HEGRENADE;
            case 45: return SMOKEGRENADE;
            case 46: return MOLOTOV;
            case 47: return DECOY;
            case 48: return INCGENADE;
            case 49: return C4;
            case 59: return KNIFE_T;
            case 60: return M4A1_SILENCER;
            case 61: return USP_SILENCER;
            case 63: return CZ75A;
            case 64: return REVOLVER;
            case 500: return KNIFE_BAYONET;
            case 505: return KNIFE_FLIP;
            case 506: return KNIFE_GUT;
            case 507: return KNIFE_KARAMBIT;
            case 508: return KNIFE_M9_BAYONET;
            case 509: return KNIFE_TACTICAL;
            case 512: return KNIFE_FALCHION;
            case 514: return KNIFE_SURVIVAL_BOWIE;
            case 515: return KNIFE_BUTTERFLY;
            case 516: return KNIFE_PUSH;
            case 519: return KNIFE_URSUS;
            case 520: return KNIFE_GYPSY_JACKKNIFE;
            case 522: return KNIFE_STILETTO;
            case 523: return KNIFE_WIDOWMAKER;
            default: return KNIFE; // Fallback to knife or empty
        }
    }
}
