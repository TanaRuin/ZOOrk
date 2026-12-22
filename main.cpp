#include "BossEnterCommand.h"
#include "RoomDefaultEnterCommand.h"
#include "NPC.h"
#include "Passage.h"
#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "ZOOrkEngine.h"


int main() {
    // ========================================================================
    // ROOM CREATION - 15 rooms themed around Genshin Impact's
    // "Song of the Welkin Moon" storyline set in Nod-Krai
    // ========================================================================

    // Room 1: Starting area
    std::shared_ptr<Room> nodKraiBorder = std::make_shared<Room>(
        "Nod-Krai Border Crossing",
        "You stand at the frozen border crossing into Nod-Krai, the northernmost reaches of Teyvat.\n"
        "Jagged ice formations rise like teeth from the permafrost, and the air shimmers with residual\n"
        "elemental energy from your crossing out of Natlan. A crescent moon hangs impossibly large on\n"
        "the horizon, its light casting everything in pale silver. The path south leads into a frost-\n"
        "covered grove, while an eastern trail winds toward distant village lights.");

    // Room 2: Hoarfrost Grove
    std::shared_ptr<Room> hoarfrostGrove = std::make_shared<Room>(
        "Hoarfrost Grove",
        "Ancient trees encased in crystalline ice form a cathedral of frozen branches overhead.\n"
        "Bioluminescent fungi pulse with soft blue light along the forest floor. Here, among the\n"
        "frosted roots, you sense the presence of a being not quite mortal — Ineffa, a spirit of\n"
        "the old moon, watches from between the trunks with eyes like twin crescents. The air\n"
        "thrums with dormant Moon Marrow energy seeping up from deep beneath the permafrost.");

    // Room 3: Frostmoon Village
    std::shared_ptr<Room> frostmoonVillage = std::make_shared<Room>(
        "Frostmoon Scions Village",
        "A settlement of the Frostmoon Scions — descendants of those who once served the Trilune.\n"
        "Yurt-like dwellings draped in silvered hide cluster around a central moonstone obelisk.\n"
        "Lauma tends a ritual fire while her companion Flins sharpens ceremonial blades nearby.\n"
        "The villagers speak in hushed tones of the Wild Hunt's return and the moon's growing\n"
        "instability. A well-worn path leads north toward the ancient Silvermoon Hall.");

    // Room 4: Silvermoon Hall
    std::shared_ptr<Room> silvermoonHall = std::make_shared<Room>(
        "Silvermoon Hall",
        "A vast hall carved from a single glacier, its walls translucent and glowing from within.\n"
        "Ornate pillars of frozen moonlight support a vaulted ceiling where aurora-like patterns\n"
        "dance endlessly. This was once the seat of the Trilune's earthly power. Now it feels\n"
        "hollow, though not empty — traces of a familiar presence linger. Columbina, the\n"
        "Damselette of the Fatui Harbingers, was here recently. A feather drifts in the still air.\n"
        "Passages lead east toward a dark cavern and south to sacred grounds.");

    // Room 5: Rerir's Lair
    std::shared_ptr<Room> rerirLair = std::make_shared<Room>(
        "Rerir's Lair Entrance",
        "The cave mouth yawns before you like a wound in the mountain, edges slick with black ice\n"
        "that seems to absorb light rather than reflect it. Deep within, you can hear the grinding\n"
        "of massive claws against stone. Rerir — the abyssal beast orchestrating the Wild Hunt —\n"
        "lurks in these depths. Claw marks the size of wagon wheels score the walls, and the stench\n"
        "of corrupted elemental energy is overwhelming. The path south opens onto a scarred battlefield.");

    // Room 6: Wild Hunt Battlefield
    std::shared_ptr<Room> wildHuntBattlefield = std::make_shared<Room>(
        "Wild Hunt Battlefield",
        "A vast frozen plain scarred by the marks of supernatural combat. Craters from elemental\n"
        "impacts dot the landscape, and spectral hoof-prints still glow faintly in the snow. The\n"
        "coalition's counterattack against the Wild Hunt took place here — you can see abandoned\n"
        "barricades and shattered weapons half-buried in ice. The echoes of battle cries seem to\n"
        "linger on the wind. East leads to a fortified outpost, south to a hidden safehouse.");

    // Room 7: Lightkeepers Outpost
    std::shared_ptr<Room> lightkeepersOutpost = std::make_shared<Room>(
        "Lightkeepers Outpost",
        "A fortified watchtower manned by the Lightkeepers — guardians who maintain the boundary\n"
        "between the mortal realm and the Wild Hunt's domain. Commander Ryan stands at the ramparts,\n"
        "scanning the horizon with a spyglass of lunar crystal. Signal fires burn in braziers of\n"
        "enchanted silver, their flames burning white rather than orange. Maps and tactical reports\n"
        "are pinned to every available surface, tracking the Hunt's movements across Nod-Krai.");

    // Room 8: Arlecchino's Safehouse
    std::shared_ptr<Room> arlecchinoSafehouse = std::make_shared<Room>(
        "Arlecchino's Safe House",
        "Hidden beneath a seemingly abandoned ice-fisher's shack lies this covert Fatui safehouse.\n"
        "The Knave — Arlecchino — operates from here, her crimson eyes gleaming in the firelight\n"
        "as she coordinates intelligence operations across Nod-Krai. Her orphans move like shadows\n"
        "between the rooms, carrying coded messages. Despite her fearsome reputation, her aid against\n"
        "the Wild Hunt is genuine — this threat endangers even the Tsaritsa's plans. South leads\n"
        "to the Moon-Prayer Festival Grounds.");

    // Room 9: Moon-Prayer Grounds
    std::shared_ptr<Room> moonPrayerGrounds = std::make_shared<Room>(
        "Moon-Prayer Festival Grounds",
        "A sacred amphitheater open to the sky, where the Frostmoon Scions once gathered to honor\n"
        "the Trilune during the three phases of the moon. Stone seats ring a central altar of\n"
        "polished obsidian that reflects the sky like a dark mirror. It is here that Columbina's\n"
        "form has begun to fade — her connection to the mortal realm weakening as the Trilune's\n"
        "power drains away. Candles of moonwax burn with pale flames around the altar's edge.\n"
        "An eastern path leads to a workshop nestled against the cliffs.");

    // Room 10: Hexenzirkel Workshop
    std::shared_ptr<Room> hexenzirkelWorkshop = std::make_shared<Room>(
        "Hexenzirkel Workshop",
        "A chaotic yet brilliant workspace belonging to Nicole and Alice of the Hexenzirkel.\n"
        "Bubbling alembics distill moonlight into liquid form, while crystalline computing\n"
        "devices process astronomical data at impossible speeds. Bookshelves overflow with tomes\n"
        "on lunar mechanics, dimensional theory, and the Hyperborean cycle. Nicole's notes on\n"
        "the blackboard reveal a disturbing truth — someone has been siphoning Trilune energy\n"
        "through artificial channels. A path leads south to an expedition camp.");

    // Room 11: Favonius Camp
    std::shared_ptr<Room> favoniusCamp = std::make_shared<Room>(
        "Knights of Favonius Camp",
        "Grand Master Varka's expedition camp sprawls across a sheltered valley, protected from\n"
        "the worst of Nod-Krai's storms by clever wind barriers. Mondstadt's finest knights train\n"
        "in the cold, their breath forming clouds as they spar. Varka himself stands before a\n"
        "war table, his massive frame dwarfing the officers around him. The Knights joined the\n"
        "coalition after receiving word that the moon's instability threatens all of Teyvat.\n"
        "The eastern path leads to an ancient gateway structure.");

    // Room 12: Hyperborean Gateway
    std::shared_ptr<Room> hyperboreanGateway = std::make_shared<Room>(
        "Hyperborean Gateway Chamber",
        "A circular chamber of impossible geometry, where the walls curve inward yet somehow\n"
        "expand into infinity. At its center stands the Hyperborean Gateway — a ring of lunar\n"
        "metal fifteen meters in diameter, its surface inscribed with prayers in a language that\n"
        "predates all known civilizations. The gateway pulses with dormant energy, waiting to\n"
        "be activated. It connects this realm to the Moon's Reflection — the dimension where\n"
        "the Trilune's true power resides. A passage south leads deeper into the mountain.");

    // Room 13: Dottore's Revelation
    std::shared_ptr<Room> dottoreRevelation = std::make_shared<Room>(
        "Dottore's Revelation Chamber",
        "A hidden laboratory filled with grotesque experiments — jars containing fragments of\n"
        "moonlight given physical form, dissected and analyzed. This is where the truth becomes\n"
        "clear: Il Dottore, the Doctor, has been the puppet master all along. His research notes\n"
        "detail how he manipulated Rerir, orchestrated the Wild Hunt, and systematically drained\n"
        "the Trilune's power for his own transcendence experiments. A trapdoor in the floor\n"
        "leads down into a shimmering dimensional rift.");

    // Room 14: Moon's Reflection Prison
    std::shared_ptr<Room> moonReflectionPrison = std::make_shared<Room>(
        "Moon's Reflection Prison",
        "You have crossed into the Moon's Reflection — a mirror dimension where everything exists\n"
        "as its lunar inverse. The sky below you is an ocean of stars, and the ground beneath\n"
        "your feet is solid moonlight. Fragments of trapped souls drift like lanterns in the\n"
        "silver void — victims of Dottore's experiments, caught between worlds. The air tastes\n"
        "of starlight and sorrow. To the north, you can see an arena of crystallized moonbeams\n"
        "where a dark figure waits. There is no turning back.");

    // Room 15: Boss Arena (uses BossEnterCommand)
    std::shared_ptr<Room> bossArena = std::make_shared<Room>(
        "Dottore's Moon Reflection Arena",
        "The final arena — a platform of crystallized moonlight suspended in the void between\n"
        "dimensions. Shattered moon fragments orbit slowly overhead like a broken halo.",
        std::make_shared<BossEnterCommand>(nullptr));

    // ========================================================================
    // PASSAGE CREATION - Connecting the 15 rooms
    // ========================================================================

    // nod-krai-border connections
    Passage::createBasicPassage(nodKraiBorder.get(), hoarfrostGrove.get(), "south", true);
    Passage::createBasicPassage(nodKraiBorder.get(), frostmoonVillage.get(), "east", true);

    // hoarfrost-grove connections
    Passage::createBasicPassage(hoarfrostGrove.get(), frostmoonVillage.get(), "east", true);

    // frostmoon-village connections
    Passage::createBasicPassage(frostmoonVillage.get(), silvermoonHall.get(), "north", true);

    // silvermoon-hall connections
    Passage::createBasicPassage(silvermoonHall.get(), rerirLair.get(), "east", true);
    Passage::createBasicPassage(silvermoonHall.get(), moonPrayerGrounds.get(), "south", true);

    // rerir-lair connections
    Passage::createBasicPassage(rerirLair.get(), wildHuntBattlefield.get(), "south", true);

    // wild-hunt-battlefield connections
    Passage::createBasicPassage(wildHuntBattlefield.get(), lightkeepersOutpost.get(), "east", true);
    Passage::createBasicPassage(wildHuntBattlefield.get(), arlecchinoSafehouse.get(), "south", true);

    // arlecchino-safehouse connections
    Passage::createBasicPassage(arlecchinoSafehouse.get(), moonPrayerGrounds.get(), "south", true);

    // moon-prayer-grounds connections
    Passage::createBasicPassage(moonPrayerGrounds.get(), hexenzirkelWorkshop.get(), "east", true);

    // hexenzirkel-workshop connections
    Passage::createBasicPassage(hexenzirkelWorkshop.get(), favoniusCamp.get(), "south", true);

    // favonius-camp connections
    Passage::createBasicPassage(favoniusCamp.get(), hyperboreanGateway.get(), "east", true);

    // hyperborean-gateway connections
    Passage::createBasicPassage(hyperboreanGateway.get(), dottoreRevelation.get(), "south", true);

    // dottore-revelation connections
    Passage::createBasicPassage(dottoreRevelation.get(), moonReflectionPrison.get(), "down", true);

    // moon-reflection-prison to boss-arena (ONE-WAY)
    Passage::createBasicPassage(moonReflectionPrison.get(), bossArena.get(), "north", false);

    // ========================================================================
    // ITEM PLACEMENT - 5 items across the world
    // ========================================================================

    Item* moonMarrowShard = new Item(
        "Moon Marrow Shard",
        "A crystallized fragment of ancient Moon Marrow, pulsing with a faint silver luminescence. "
        "It feels warm to the touch despite its icy appearance, and hums with a frequency just "
        "below the threshold of hearing.");

    Item* frostmoonTalisman = new Item(
        "Frostmoon Talisman",
        "A protective charm crafted by the Frostmoon Scions, inscribed with prayers to the moon "
        "goddess. The talisman is carved from mammoth ivory and threaded on a cord of woven "
        "moonsilk. It glows faintly when danger is near.");

    Item* columbinaFeather = new Item(
        "Columbina's Feather",
        "A delicate white feather that radiates an otherworldly warmth, left behind by the "
        "Damselette. It seems to float slightly even when held, as if gravity has less claim "
        "on it than on ordinary matter. Faint singing can be heard when you hold it to your ear.");

    Item* abyssalCoreFragment = new Item(
        "Abyssal Core Fragment",
        "A dark, pulsating fragment torn from Rerir's abyssal form during the Wild Hunt. It "
        "writhes with contained malice, black tendrils of energy curling around its crystalline "
        "surface. Handle with extreme caution — prolonged exposure may attract abyssal entities.");

    Item* hyperboreanKey = new Item(
        "Hyperborean Key",
        "An ancient key forged from lunar metal, required to activate the Hyperborean Gateway. "
        "Its teeth are shaped like moon phases — new, waxing, full, waning — and it resonates "
        "with a deep harmonic tone when pointed toward the Gateway chamber.");

    // Place items in their respective rooms
    hoarfrostGrove->addItem(moonMarrowShard);
    frostmoonVillage->addItem(frostmoonTalisman);
    silvermoonHall->addItem(columbinaFeather);
    rerirLair->addItem(abyssalCoreFragment);
    hyperboreanGateway->addItem(hyperboreanKey);

    // ========================================================================
    // NPC PLACEMENT - NPCs with dialogue trees placed in their rooms
    // ========================================================================

    // Rafael - Guide NPC at the starting border crossing
    NPC* rafael = new NPC(
        "Rafael",
        "A weathered traveler with kind eyes and a fur-lined cloak. He carries a worn journal filled with notes about Nod-Krai.",
        {"Traveler! I'm Rafael, your guide through Nod-Krai. This frozen land holds many secrets.",
         "Collect everything you find — Moon Marrow Shards, talismans, feathers, keys. You'll need them all.",
         "The path ahead splits many ways. Explore thoroughly before heading to the arena.",
         "Remember: the more prepared you are, the easier the final confrontation will be."});
    nodKraiBorder->addNPC(rafael);

    // Ineffa - Moon spirit in the Hoarfrost Grove
    NPC* ineffa = new NPC(
        "Ineffa",
        "A translucent spirit with crescent-shaped eyes, hovering between the frozen tree trunks. Her form flickers like moonlight through clouds.",
        {"The Moon Marrow... it seeps from below. This grove is where the old power bleeds through.",
         "Take the shard if you dare. It resonates with the Trilune's dormant energy.",
         "The trees remember a time when three moons hung in harmony."});
    hoarfrostGrove->addNPC(ineffa);

    // Lauma - Frostmoon Scions elder in the village
    NPC* lauma = new NPC(
        "Lauma",
        "A dignified elder of the Frostmoon Scions, her silver hair braided with moonstone beads. She tends the ritual fire with practiced grace.",
        {"Welcome, outsider. I am Lauma of the Frostmoon Scions. We guard the old ways.",
         "The talisman I crafted carries our ancestors' blessings. Take it for protection.",
         "The Wild Hunt rides again... we fear what lurks in the north."});
    frostmoonVillage->addNPC(lauma);

    // Flins - Warrior in Frostmoon Village
    NPC* flins = new NPC(
        "Flins",
        "A young warrior sharpening ceremonial blades, his expression grim. Scars on his arms tell of past encounters with the Wild Hunt.",
        {"The Wild Hunt's howls grow louder each night. Something drives them to frenzy.",
         "Be careful in the northern caves. Rerir's corruption spreads like black ice."});
    frostmoonVillage->addNPC(flins);

    // Columbina - Fatui Harbinger in Silvermoon Hall
    NPC* columbina = new NPC(
        "Columbina",
        "The Damselette of the Fatui Harbingers, ethereal and unsettling. She hums a melody that seems to resonate with the hall itself.",
        {"Ah... a visitor. I am Columbina. The moon's song grows weaker by the day.",
         "When you face the Sovereign, beware its prohibitions. Each moon phase forbids a different action.",
         "Iridescent blocks attacks, Frost blocks item use, Eternal blocks defense. Remember this well."});
    silvermoonHall->addNPC(columbina);

    // Ryan - Lightkeepers Commander at the outpost
    NPC* ryan = new NPC(
        "Ryan",
        "Commander of the Lightkeepers division, standing vigilant at the ramparts. His lunar crystal spyglass hangs at his belt.",
        {"Commander Ryan, Lightkeepers division. We've been tracking the prohibition patterns.",
         "The Sovereign rotates its moons every few turns. Watch the cycle — plan your moves around it.",
         "If you get caught by a prohibition, the penalty damage can add up quickly. Stay sharp."});
    lightkeepersOutpost->addNPC(ryan);

    // Arlecchino - The Knave in her safehouse
    NPC* arlecchino = new NPC(
        "Arlecchino",
        "The Knave, Fourth of the Fatui Harbingers. Her crimson eyes gleam with cold intelligence as she studies maps on her desk.",
        {"The Knave sees all, Traveler. Your inventory determines your fate against the Sovereign.",
         "Collect all five artifacts and you'll find the battle... manageable. Miss them, and suffer.",
         "The Hyperborean Key is critical. Without it, the countdown cannot be stopped."});
    arlecchinoSafehouse->addNPC(arlecchino);

    // Wanderer - Ally in the Hexenzirkel Workshop
    NPC* wanderer = new NPC(
        "Wanderer",
        "A young man in a wide-brimmed hat, leaning against a bookshelf with crossed arms. His expression is a mix of boredom and barely-contained fury.",
        {"Tch. You again. Fine — if you've gathered everything, I'll lend you my power in the arena.",
         "That madman Dottore... I have a personal score to settle with every one of his segments.",
         "Come prepared and we fight together. Come empty-handed and you're on your own."});
    hexenzirkelWorkshop->addNPC(wanderer);

    // Matthew - Knight at Favonius Camp
    NPC* matthew = new NPC(
        "Matthew",
        "A disciplined Knight of Favonius, his armor bearing the Mondstadt crest. He studies battle reports with intense focus.",
        {"Knight Matthew, reporting. Grand Master Varka has briefed me on the Trilune mechanics.",
         "When the Sovereign reaches low health, it triggers the 'Unzipping the False Sky' countdown.",
         "You'll have exactly 3 turns to use the Hyperborean Key. Miss that window and it's over."});
    favoniusCamp->addNPC(matthew);

    // Varka - Grand Master at Favonius Camp
    NPC* varka = new NPC(
        "Varka",
        "Grand Master Varka, a mountain of a man whose presence commands the entire camp. His legendary claymore rests against the war table.",
        {"Grand Master Varka. The countdown is the critical moment — prepare the Key before engaging.",
         "Moon Replica Shades appear at the Sovereign's HP thresholds. Eliminate them quickly."});
    favoniusCamp->addNPC(varka);

    // ========================================================================
    // START THE ENGINE
    // ========================================================================

    ZOOrkEngine zoork(nodKraiBorder);
    zoork.run();

    return 0;
}
