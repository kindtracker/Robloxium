local function Run(Command, ...)
	Command = string.format(Command, ...)
	print(Command)

	local Success = os.execute(Command)

	if Success ~= true and Success ~= 0 then
		os.exit(1)
	end
end

Run("mkdir -p Vendors")

Run("glad --api gl:core=3.3 --out-path Vendors/Glad c")
Run("curl -L https://raw.githubusercontent.com/nothings/stb/master/stb_image.h -o Vendors/stb_image.h")
