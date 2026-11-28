#define AppName "TPFanControl Preview"
#define AppVersion "0.1-preview"

[Setup]
AppId={{84659C0A-7F48-491A-955A-8F259C881C12}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher=TPFanControl community
DefaultDirName={localappdata}\TPFanControl-Preview
DefaultGroupName={#AppName}
PrivilegesRequired=lowest
OutputDir=..\dist
OutputBaseFilename=TPFanControl-Preview-Setup
SetupIconFile=..\fancontrol\res\app.ico
UninstallDisplayIcon={app}\TPFanControl.exe
WizardStyle=modern
Compression=lzma2
SolidCompression=yes
CloseApplications=yes
RestartApplications=no
DisableProgramGroupPage=yes
InfoBeforeFile=preview-information.txt

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Shortcuts:"; Flags: unchecked
Name: "startup"; Description: "Start TPFC when I sign in (asks for administrator permission each time)"; GroupDescription: "Startup:"; Flags: unchecked

[Files]
Source: "..\fancontrol\Release\TPFanControl.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\TPFCIcon\Release\tpfcicon.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\TPFCIcon_noballons\Release\tpfcicon_noballons.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\startup\TPFCStartup.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\fancontrol\TPFanControl.ini"; DestDir: "{app}"; Flags: onlyifdoesntexist uninsneveruninstall
Source: "..\LICENSE"; DestDir: "{app}"; Flags: ignoreversion
Source: "preview-information.txt"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\TPFanControl.exe"; WorkingDir: "{app}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\TPFanControl.exe"; WorkingDir: "{app}"; Tasks: desktopicon
Name: "{userstartup}\TPFanControl Preview (Startup)"; Filename: "{app}\TPFCStartup.exe"; WorkingDir: "{app}"; Tasks: startup
