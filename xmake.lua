set_xmakever("3.0.0")

includes("../CommonLibRE5")

set_project("SoloMeleeCombo")
set_version("1.0.0")
set_languages("c++23")
set_warnings("allextra")

add_rules("mode.debug", "mode.releasedbg")

target("SoloMeleeCombo")
    add_rules("commonlibre5.plugin", {
        name = "SoloMeleeCombo",
        author = "LuBuCake",
        title = "Solo Melee Combo",
        description = "Finish melee combos on enemies without a partner",
    })
    set_symbols("debug")
    add_files("src/**.cpp")
