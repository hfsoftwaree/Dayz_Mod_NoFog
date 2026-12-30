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
    protected bool m_HFAtivo;
    protected bool m_HFSincronizado;
    protected bool m_HFVerificado;
    protected float m_HFFog;
    protected float m_HFFogMin;
    protected float m_HFFogMax;
    protected float m_HFDistancia;
    protected float m_HFAltura;
    protected float m_HFBias;

    override void OnInit()
    {
        super.OnInit();

        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(HFAtualizar, 5000, false);
        GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(HFAtualizar, 10000, true);
    }

    // Le o JSON de novo a cada 10 segundos
    protected void HFAtualizar()
    {
        string world;
        GetGame().GetWorldName(world);
        world.ToLower();

        string root = "$profile:HF";
        string folder = root + "/NoFog";
        string path = folder + "/Config.json";
        string error;

        HFNoFogConfig config = new HFNoFogConfig();

        if (FileExist(path))
        {
            // JSON com erro: mantem o estado atual e nao sobrescreve o arquivo
            if (!JsonFileLoader<HFNoFogConfig>.LoadFile(path, config, error))
            {
                Print("[HF_NoFog] Erro no Config.json: " + error);
                if (m_HFAtivo)
                    HFRemover();
                return;
            }
        }
        else
        {
            MakeDirectory(root);
            MakeDirectory(folder);
        }

        if (!config.Mapas)
            config.Mapas = new array<ref HFNoFogMap>();

        TStringArray mapas = {"chernarusplus", "enoch", "nasdara", "sakhal", "banov", "deerisle"};
        if (mapas.Find(world) == -1)
            mapas.Insert(world);

        bool mudou = false;

        // Repoe como false qualquer mapa que esteja faltando
        foreach (string nome : mapas)
        {
            bool existe = false;

            foreach (HFNoFogMap atual : config.Mapas)
            {
                if (!atual)
                    continue;

                string nomeAtual = atual.Mapa;
                nomeAtual.ToLower();

                if (nomeAtual == nome)
                    existe = true;
            }

            if (!existe)
            {
                config.Mapas.Insert(new HFNoFogMap(nome));
                mudou = true;
            }
        }

        // Na primeira leitura regrava para repor tambem campos apagados
        if (mudou || !m_HFSincronizado)
        {
            if (JsonFileLoader<HFNoFogConfig>.SaveFile(path, config, error))
                m_HFSincronizado = true;
            else
                Print("[HF_NoFog] Erro ao salvar: " + error);
        }

        bool semNeblina = false;

        foreach (HFNoFogMap item : config.Mapas)
        {
            if (!item)
                continue;

            string mapa = item.Mapa;
            mapa.ToLower();

            if (mapa == world)
                semNeblina = item.SemNeblina;
        }

        // Diagnostico: apagar depois dos testes
        Weather w = GetGame().GetWeather();
        Print(string.Format("[HF_NoFog] sem=%1 fog=%2 dist=%3 altura=%4 bias=%5", semNeblina, w.GetFog().GetActual(), w.GetDynVolFogDistanceDensity(), w.GetDynVolFogHeightDensity(), w.GetDynVolFogHeightBias()));

        if (semNeblina)
        {
            if (!m_HFAtivo)
            {
                HFGuardar();
                m_HFAtivo = true;
                Print("[HF_NoFog] Neblina removida em " + world);
            }

            HFRemover();
        }
        else if (m_HFAtivo)
        {
            HFRestaurar();
            m_HFAtivo = false;
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(HFReenviar, 3000, false);
            GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(HFReenviar, 15000, false);
            Print("[HF_NoFog] Neblina restaurada em " + world);
        }

        if (!m_HFVerificado)
        {
            // Sobra de uma remocao salva antes do reinicio
            if (!semNeblina && GetGame().GetWeather().GetDynVolFogHeightBias() <= -499)
            {
                m_HFDistancia = 0.02;
                m_HFAltura = 0.95;
                HFRestaurar();
            }
            m_HFVerificado = true;
        }
    }

    // Guarda os valores antes de remover, para poder devolver depois
    protected void HFGuardar()
    {
        Weather weather = GetGame().GetWeather();

        m_HFFog = weather.GetFog().GetActual();
        weather.GetFog().GetLimits(m_HFFogMin, m_HFFogMax);
        m_HFDistancia = weather.GetDynVolFogDistanceDensity();
        m_HFAltura = weather.GetDynVolFogHeightDensity();
        m_HFBias = weather.GetDynVolFogHeightBias();

        // Sobra de remocao anterior: usa valores provisorios
        if (m_HFBias <= -499)
        {
            m_HFDistancia = 0.02;
            m_HFAltura = 0.95;
            m_HFBias = 0.0;
        }
    }

    protected void HFRemover()
    {
        Weather weather = GetGame().GetWeather();

        weather.GetFog().SetLimits(0.0, 0.0);
        weather.GetFog().Set(0.0, 0.0, 3600);
        weather.SetDynVolFogDistanceDensity(0.0, 0);
        weather.SetDynVolFogHeightDensity(0.0, 0);
        weather.SetDynVolFogHeightBias(-500.0, 0);
    }

    protected void HFRestaurar()
    {
        Weather weather = GetGame().GetWeather();

        // Limites salvos como zero sao sobra de remocao anterior
        if (m_HFFogMax <= 0)
        {
            m_HFFogMin = 0.0;
            m_HFFogMax = 1.0;
        }

        weather.GetFog().SetLimits(m_HFFogMin, m_HFFogMax);
        weather.GetFog().Set(m_HFFog, 0, 0);

        // Valores provisorios ate o jogo recalcular
        weather.SetDynVolFogDistanceDensity(m_HFDistancia, 0);
        weather.SetDynVolFogHeightDensity(m_HFAltura, 0);
        weather.SetDynVolFogHeightBias(m_HFBias, 0);

        // Forca um novo ciclo de clima
        weather.GetOvercast().Set(weather.GetOvercast().GetActual(), 0, 0);
    }

    // Reenvia os valores com transicao para atualizar quem ja esta conectado
    protected void HFReenviar()
    {
        // Se a neblina foi removida de novo, nao faz nada
        if (m_HFAtivo)
            return;

        Weather weather = GetGame().GetWeather();

        weather.GetFog().Set(weather.GetFog().GetActual(), 5, 0);
        weather.SetDynVolFogDistanceDensity(weather.GetDynVolFogDistanceDensity(), 5);
        weather.SetDynVolFogHeightDensity(weather.GetDynVolFogHeightDensity(), 5);
        weather.SetDynVolFogHeightBias(weather.GetDynVolFogHeightBias(), 5);
    }
};