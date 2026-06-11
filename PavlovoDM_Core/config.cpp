class CfgPatches
{
    class PavlovoDM_Core
    {
        requiredAddons[] = {"DZ_Data"};
    };
};

class CfgMods
{
    class PavlovoDM_Core
    {
        dir = "PavlovoDM_Core";
        name = "PavlovoDM Core";
        type = "mod";

        class defs
        {
            class gameScriptModule
            {
                files[] = {"PavlovoDM_Core/scripts/3_Game"};
            };

            class missionScriptModule
            {
                files[] = {"PavlovoDM_Core/scripts/5_Mission"};
            };
        };
    };
};