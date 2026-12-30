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
                files[] = {"ZHF_NoFog/NoFog/scripts/5_Mission"};
            };
        };
    };
};