local Prefix = ""
local CFlags =
	"-O0 -g1 -Wall -Wextra -Wno-discarded-qualifiers -Wno-switch -pipe -fsanitize=address,undefined -IInclude -IVendors -IVendors/Glad/include -ISource -ISource/LowRenderer -ISource/Logging -ISource/Parser -ISource/Engine -ISource/Engine/Renderer -ISource/Engine/XmlParser -ISource/Engine/Parser -ISource/Engine/Random -ISource/Engine/Helpers -ISource/Engine/Input -ISource/Engine/Character -ISource/Engine/Enums"
local LDFlags = "-lSDL2 -lm -fsanitize=address,undefined"

local CCompiler = Prefix .. "ccache cc"
local Linker = Prefix .. "ccache cc"

local Output = "Robloxium"

local CFiles = {
	"Source/Main.c",
	"Source/Logging/Logger.c",
	"Source/LowRenderer/LowLevelRenderer.c",
	"Source/Engine/Instance.c",
	"Source/Engine/EngineMain.c",
	"Source/Engine/Random/Rng.c",
	"Source/Engine/Input/Input.c",
	"Source/Engine/Helpers/File.c",
	"Source/Engine/Renderer/Mesh.c",
	"Source/Engine/Enums/EnumItem.c",
	"Source/Engine/Enums/PartType.c",
	"Source/Engine/Enums/BrickColor.c",
	"Source/Engine/Renderer/Instance.c",
	"Source/Engine/Renderer/Shader.c",
	"Source/Engine/Renderer/Texture.c",
	"Source/Engine/Renderer/Renderer.c",
	"Source/Engine/Character/Camera.c",
	"Source/Engine/XmlParser/XmlParser.c",
	"Source/Engine/Parser/ProjectParser.c",

	"Vendors/Glad/src/gl.c",
}

local function Run(Command, ...)
	Command = string.format(Command, ...)
	print(Command)

	local Success = os.execute(Command)

	if Success ~= true and Success ~= 0 then
		os.exit(1)
	end
end

local ObjectFiles = {}
local Commands = {}

Run("rm -rf Build")
Run("mkdir -p Build")

for _, CFile in ipairs(CFiles) do
	local ObjectFile = "Build/" .. CFile .. ".o"
	local Folder = CFile:match("(.+)/[^/]+$")

	Run("mkdir -p Build/%s", Folder)

	local Command = string.format("%s %s -c %s -o %s", CCompiler, CFlags, CFile, ObjectFile)

	table.insert(ObjectFiles, ObjectFile)
	table.insert(Commands, Command)
end

Run("mkdir -p Build")

local Script = io.open("Build/Compile.sh", "w")

Script:write("#!/bin/sh\n")
Script:write("STATUS=0\n")

for _, Command in ipairs(Commands) do
	Script:write(string.format("echo %s; %s &\n", Command, Command))
end

Script:write([[
for PID in $(jobs -p); do
    wait "$PID" || STATUS=1
done

exit "$STATUS"
]])

Script:close()

Run("nice -n 20 sh Build/Compile.sh")

ObjectFiles = table.concat(ObjectFiles, " ")

Run("%s %s %s -o %s", Linker, ObjectFiles, LDFlags, Output)
