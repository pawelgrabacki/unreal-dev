import unreal

# Label shown in the menu : asset path
TOOLS = {
    "PG Tools":    "/Game/Tools/EUW_PG_Tools",
    "Scene Debug": "/Game/Tools/Scene-Debug",
}

menus = unreal.ToolMenus.get()
main = menus.find_menu("LevelEditor.MainMenu")
custom = main.add_sub_menu("CustomTools", "", "Custom_Tools", "Custom_Tools", "My custom tools")

for label, path in TOOLS.items():
    entry = unreal.ToolMenuEntry(
        name="Open_" + label.replace(" ", "_"),
        type=unreal.MultiBlockType.MENU_ENTRY,
    )
    entry.set_label(label)
    entry.set_string_command(
        unreal.ToolMenuStringCommandType.PYTHON, "",
        f'unreal.get_editor_subsystem(unreal.EditorUtilitySubsystem).spawn_and_register_tab(unreal.load_asset("{path}"))'
    )
    custom.add_menu_entry("Main", entry)

menus.refresh_all_widgets()