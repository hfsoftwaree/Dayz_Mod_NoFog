class CfgPatches
{
    class HF_NoFog
    {
        units[] = {};
        weapons[] = {};
        requiredVersion = 0.1;
        requiredAddons[] = {"DZ_Data", "DZ_Scripts"};
    };
};

class CfgMods
{
    class HF_NoFog
    {
        type = "mod";
        dependencies[] = {"Mission"};
        class defs
        {
            class missionScriptModule
            {
                files[] = {"zhfbrpack/NoFog/scripts/5_Mission"};
            };
        };
    };
};

class CfgWorlds
{
    class DefaultWorld;
    class CAWorld: DefaultWorld {};

    class ChernarusPlus: CAWorld
    {
        mapTextureOpened = "DayOne\DayOne\data\chernarus_4k_co.paa";
    };
    class Enoch: CAWorld
    {
        mapTextureOpened = "DayOne\DayOne\data\enoch_4k_co.paa";
    };
	class Nasdara: CAWorld
    {
        mapTextureOpened = "DayOne\DayOne\data\nasdara_4k_co.paa";
    };
	class Sakhal: CAWorld
    {
        mapTextureOpened = "DayOne\DayOne\data\sakhal_4k_co.paa";
    };
    class Banov: CAWorld
    {
        mapTextureOpened = "Banov\Banov\data\map_BANOV_co.paa";
    };
	class DeerIsle: CAWorld
    {
        mapTextureOpened = "Banov\Banov\data\map_deerisle_co.paa";
    };
};
