// NAME: unitconverter v2.0.1
// DATE: 20261209-20261210
// FILE: Program.cs
// DESC: Converts a selection of units in both directions.
// TODO:
// v2.0.0: Moved to csharp
// v2.0.1: Updated this thing and made it so dll and pdb files don't form when publishing project
// v2.1.0: Interactive update + minor ui fixes (useful buttons and empty output and dropdown rounding fixes)
// v2.2.0: Interactive update + more ui changes

using Avalonia;
using System;

namespace unitconverter_cs_avalonia;

class Program
{
    // Initialization code. Don't use any Avalonia, third-party APIs or any
    // SynchronizationContext-reliant code before AppMain is called: things aren't initialized
    // yet and stuff might break.
    [STAThread]
    public static void Main(string[] args) => BuildAvaloniaApp()
        .StartWithClassicDesktopLifetime(args);

    // Avalonia configuration, don't remove; also used by visual designer.
    public static AppBuilder BuildAvaloniaApp()
        => AppBuilder.Configure<App>()
            .UsePlatformDetect()
#if DEBUG
            .WithDeveloperTools()
#endif
            .WithInterFont()
            .LogToTrace();
}
