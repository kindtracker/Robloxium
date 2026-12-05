local Prefix = ""
local CFlags =
	"-O0 -g -Wall -Wextra -fsanitize=undefined,address -IInclude -IVendors/Glad/include -ISource -ISource/LowRenderer -ISource/Logging -ISource/Parser -ISource/Engine -ISource/Engine/Renderer -ISource/Engine/XmlParser"
local LDFlags = "-O0 -g -lSDL2 -fsanitize=undefined,address"

local CCompiler = Prefix .. "cc"
local Linker = Prefix .. "cc"

local Output = "Robloxium"

local CFiles = {
	"Source/Main.c",
	"Source/LowRenderer/LowLevelRenderer.c",
	"Source/Logging/Logger.c",
	"Source/Engine/XmlParser/XmlParser.c",
	"Source/Engine/EngineMain.c",
	"Source/Engine/ProjectParser.c",
	"Source/Engine/Instance.c",
	"Source/Engine/Rng.c",
	"Source/Engine/Renderer/Renderer.c",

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

Run("rm -rf Build")
Run("mkdir -p Build")

for _, CFile in ipairs(CFiles) do
	local ObjectFile = "Build/" .. CFile .. ".o"
	local Folder = CFile:match("(.+)/[^/]+$")

	Run("mkdir -p Build/%s", Folder)
	Run("%s %s -c %s -o %s", CCompiler, CFlags, CFile, ObjectFile)

	table.insert(ObjectFiles, ObjectFile)
end

ObjectFiles = table.concat(ObjectFiles, " ")

Run("%s %s %s -o %s", Linker, ObjectFiles, LDFlags, Output)
