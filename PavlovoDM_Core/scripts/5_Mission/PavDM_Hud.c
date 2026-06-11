class PavDM_Hud
{
    static Widget m_Root;
    static TextWidget m_ScoreText;
    static TextWidget m_MessageText;
    static ref Timer m_MessageTimer;

    static void Init()
    {
        if (m_Root)
            return;

        m_Root = GetGame().GetWorkspace().CreateWidgets("PavlovoDM_Core/gui/layouts/PavDM_Hud.layout");

        if (m_Root)
        {
            m_ScoreText = TextWidget.Cast(m_Root.FindAnyWidget("PavDMScoreText"));
            m_MessageText = TextWidget.Cast(m_Root.FindAnyWidget("PavDMMessageText"));

            if (m_ScoreText)
                m_ScoreText.SetText("SW 0  |  NE 0");

            if (m_MessageText)
                m_MessageText.SetText("");
        }

        m_MessageTimer = new Timer(CALL_CATEGORY_GUI);
    }

    static void SetScore(int swScore, int neScore)
    {
        Init();

        if (m_ScoreText)
            m_ScoreText.SetText("SW " + swScore.ToString() + "  |  NE " + neScore.ToString());
    }

    static void ShowMessage(string message)
    {
        Init();

        if (m_MessageText)
            m_MessageText.SetText(message);

        if (m_MessageTimer)
            m_MessageTimer.Run(4.0, null, "PavDM_ClearMessage", NULL, false);
    }
}

void PavDM_ClearMessage()
{
    if (PavDM_Hud.m_MessageText)
        PavDM_Hud.m_MessageText.SetText("");
}

modded class MissionGameplay
{
    override void OnInit()
    {
        super.OnInit();
        PavDM_Hud.Init();
    }

    void OnRPC(PlayerIdentity sender, Object target, int rpc_type, ParamsReadContext ctx)
    {
        if (rpc_type == PAVLOVO_DM_RPC_HUD_MESSAGE)
        {
            Param1<string> data;

            if (ctx.Read(data))
                PavDM_Hud.ShowMessage(data.param1);

            return;
        }

        if (rpc_type == PAVLOVO_DM_RPC_SCORE)
        {
            Param2<int, int> scoreData;

            if (ctx.Read(scoreData))
                PavDM_Hud.SetScore(scoreData.param1, scoreData.param2);

            return;
        }

    }
}