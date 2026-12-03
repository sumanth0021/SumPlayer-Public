#define VersionHandle FileOpen(SourcePath + "..\VERSION")
#define PlayerVersion Trim(FileRead(VersionHandle))
#expr FileClose(VersionHandle)

[Setup]
AppId=Samekn Player
AppName=Samekn Player
AppVersion={#PlayerVersion}
VersionInfoVersion={#PlayerVersion}
VersionInfoCompany=Samekn
VersionInfoProductName=Samekn Player
AppPublisher=Samekn
DefaultDirName={autopf}\SameknPlayer
DefaultGroupName=Samekn Player
UninstallDisplayIcon={app}\SameknPlayer.exe
OutputDir=output
OutputBaseFilename=SameknPlayerSetup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64

[Files]
Source: "..\build-x64\Release\vc_redist.x64.exe"; DestDir: "{app}"
Source: "..\build-x64\Release\SameknPlayer.exe"; DestDir: "{app}"
Source: "..\build-x64\Release\*"; Excludes: "*.exe"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Samekn Player"; Filename: "{app}\SameknPlayer.exe"
Name: "{group}\Uninstall Samekn Player"; Filename: "{uninstallexe}"
Name: "{autodesktop}\Samekn Player"; Filename: "{app}\SameknPlayer.exe"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"

[Run]
Filename: "{app}\vc_redist.x64.exe"; Parameters: "/quiet /norestart"; StatusMsg: "Installing required components..."; Flags: waituntilterminated skipifsilent
Filename: "{app}\SameknPlayer.exe"; Description: "Launch Samekn Player"; Flags: nowait postinstall skipifsilent
