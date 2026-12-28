class HFNoFogMap
{
    string Mapa;
    bool SemNeblina;

    void HFNoFogMap(string mapa = "", bool semNeblina = false)
    {
        Mapa = mapa;
        SemNeblina = semNeblina;
    }
};

class HFNoFogConfig
{
    ref array<ref HFNoFogMap> Mapas = new array<ref HFNoFogMap>();
};

modded class MissionServer
{
    protected ref HFNoFogConfig m_HFNoFog;

    override void OnInit()
    {
        super.OnInit();

        HFLoadNoFog();

        if (!HFMapEnabled())
            return;

        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(HFApplyNoFog, 5000, false);
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(HFApplyNoFog, 60000, true);
    }

    protected void HFLoadNoFog()
    {
        string root = "$profile:HF";
        string folder = root + "/NoFog";
        string path = folder + "/Config.json";

        m_HFNoFog = new HFNoFogConfig();

        if (!FileExist(root))
            MakeDirectory(root);

        if (!FileExist(folder))
            MakeDirectory(folder);

        string error;

        if (FileExist(path))
        {
            // JSON com erro: nao sobrescreve o arquivo do usuario
            if (!JsonFileLoader<HFNoFogConfig>.LoadFile(path, m_HFNoFog, error))
            {
                Print("[HF_NoFog] Erro no Config.json: " + error);
                m_HFNoFog = new HFNoFogConfig();
                return;
            }
        }

        if (!m_HFNoFog.Mapas)
            m_HFNoFog.Mapas = new array<ref HFNoFogMap>();

        bool changed = false;

        TStringArray defaults = {"chernarusplus", "enoch", "nasdara", "sakhal", "banov", "deerisle"};

        // inclui tambem o mapa atual, caso nao esteja na lista
        string world;
        GetGame().GetWorldName(world);
        world.ToLower();
        defaults.Insert(world);

        foreach (string mapName : defaults)
        {
            if (!HFFindMap(mapName))
            {
                m_HFNoFog.Mapas.Insert(new HFNoFogMap(mapName));
                changed = true;
            }
        }

        if (changed && !JsonFileLoader<HFNoFogConfig>.SaveFile(path, m_HFNoFog, error))
            Print("[HF_NoFog] Erro ao salvar: " + error);
    }

    protected HFNoFogMap HFFindMap(string mapName)
    {
        mapName.ToLower();

        foreach (HFNoFogMap item : m_HFNoFog.Mapas)
        {
            if (!item)
                continue;

            string name = item.Mapa;
            name.ToLower();

            if (name == mapName)
                return item;
        }

        return null;
    }

    protected bool HFMapEnabled()
    {
        string world;
        GetGame().GetWorldName(world);
        world.ToLower();
        Print("[HF_NoFog] Mapa atual: " + world);

        HFNoFogMap item = HFFindMap(world);

        if (!item)
            return false;

        return item.SemNeblina;
    }

    protected void HFApplyNoFog()
    {
        Weather weather = GetGame().GetWeather();

        weather.GetFog().SetLimits(0.0, 0.0);
        weather.GetFog().Set(0.0, 0.0, 3600);

        weather.SetDynVolFogDistanceDensity(0.0);
        weather.SetDynVolFogHeightDensity(0.0);
    }
};