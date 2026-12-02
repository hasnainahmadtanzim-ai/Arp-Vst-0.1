[Setup]
AppName=Arp Test Plugins
AppVersion=0.1
DefaultDirName={autopf}\ArpTestPlugins
DisableDirPage=yes
DisableProgramGroupPage=yes
OutputBaseFilename=ArpTest-Setup
Compression=lzma
PrivilegesRequired=admin
ArchitecturesInstallIn64BitMode=x64

[Files]
Source: "..\dist\Arp Test FX.vst3\*"; DestDir: "{commoncf64}\VST3\Arp Test FX.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "..\dist\Arp Test Inst.vst3\*"; DestDir: "{commoncf64}\VST3\Arp Test Inst.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
