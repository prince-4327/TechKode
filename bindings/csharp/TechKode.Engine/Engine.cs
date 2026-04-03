namespace TechKode.Engine;

public sealed class Engine
{
    public string AppName { get; }

    public Engine(string appName)
    {
        AppName = appName;
    }

    public string BootMessage()
    {
        return $"[C# Binding] Booting {AppName}";
    }
}
