local function Run(Command, ...)
	Command = string.format(Command, ...)
	print(Command)

	local Success = os.execute(Command)

	if Success ~= true and Success ~= 0 then
		os.exit(1)
	end
end

Run("glad --api gl:core=3.3 --out-path Vendors/Glad c")
