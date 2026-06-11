modded class ChatInputMenu
{
    override bool OnChange(Widget w, int x, int y, bool finished)
    {
        if (!finished)
            return false;

        EditBoxWidget editBox = EditBoxWidget.Cast(layoutRoot.FindAnyWidget("InputEditBoxWidget"));

        string text = "";
        if (editBox)
            text = editBox.GetText();

        text.ToLower();
        text.TrimInPlace();

        if (text != "")
        {
            if (PavDM_IsCommand(text))
            {
                Param1<string> data = new Param1<string>(text);
                GetGame().RPCSingleParam(null, PAVLOVO_DM_RPC_COMMAND, data, true);
            }
            else
            {
                PavDM_Hud.ShowMessage("Local chat is disabled");
            }
        }

        GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(Close, 100, false);
        GetUApi().GetInputByID(UAPersonView).Supress();

        return true;
    }

    bool PavDM_IsCommand(string text)
    {
        if (text == "sw") return true;
		if (text == "ne") return true;
		if (text == "1") return true;
		if (text == "2") return true;
		if (text == "3") return true;
		if (text == "4") return true;
		if (text == "5") return true;
		if (text == "score") return true;
		if (text == "help") return true;

		return false;
    }
}