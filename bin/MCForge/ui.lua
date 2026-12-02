print("ui.lua starts")
X = 702
Y = 448
XM = X/2
YM = Y/2

local VM = Screen.getMode()
Screen.setMode(VM.mode, X, Y, VM.colorMode, VM.interlace, VM.field)
print("vmode changed to ", X, " ", Y)
--bc I hate calling Color.new() repeatedly for the same thing
C = {
  BLUE=Color.new(0,0,128);
  TEAL=Color.new(0,128,128);
  GREY=Color.new(128,128,128);
  RED=Color.new(200,20,20);
  YELLOW=Color.new(200,200,0);
  WGREY=Color.new(100,100,100,120);
  SWHITE=Color.new(250,250,250);
  GREEN=Color.new(10, 200, 10);
  BASE=Color.new(128, 128, 128);
  BLACK=Color.new(0,0,0);
}


function Font.ftPrintMultiLineAligned(font, x, y, spacing, width, height, text, color)
  local internal_y = y
  local COL = 128
  if type(color) == "number" then COL = color end
  for line in text:gmatch("([^\n]*)\n?") do
    Font.ftPrint(font, x, internal_y, 8, width, height, line, COL)
    internal_y = internal_y+spacing
  end
end


function DrawbarNbg(x, y, prog, col)
	Graphics.drawRect(x-(prog*2), y, prog*4, 5, col)
end
print("initializing fonts...")
Font.ftInit()
FNT = {
  Font.ftLoad("MCForge/fnt/JetBrainsMono-Bold.ttf"),
  Font.ftLoad("MCForge/fnt/JetBrainsMono-Medium.ttf"),
  Font.ftLoad("MCForge/fnt/JetBrainsMono-Bold.ttf"),
  Font.ftLoad("MCForge/fnt/JetBrainsMono-Medium.ttf"),
}

Font.ftSetCharSize(FNT[3], 900, 900)
Font.ftSetCharSize(FNT[4], 900, 900)
