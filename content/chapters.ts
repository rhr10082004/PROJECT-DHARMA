export type Chapter = {
  name: string;
  region: string;
  landscape: "kingdom" | "forest" | "temple" | "highlands" | "battlefield";
  chapterLine: string;
  objective: string;
  encounter: string | null;
  synopsis: string;
  gameplay: string;
  targetDuration: string;
};

export const chapters = [
  {
    name: "The Birth of Rama",
    region: "Ayodhya",
    landscape: "kingdom",
    chapterLine: "Begin royal training in Ayodhya",
    objective: "Explore Ayodhya, learn movement and fundamental combat, and begin archery and sword training.",
    encounter: null,
    synopsis: "King Dasharatha's family welcomes Rama, Bharata, Lakshmana, and Shatrughna. The princes grow up in Ayodhya, learning from their royal teachers.",
    gameplay: "Archery, sword training, movement, exploration, and fundamental combat.",
    targetDuration: "2–3 hours",
  },
  {
    name: "The Warrior's Journey",
    region: "Sacred Forests",
    landscape: "forest",
    chapterLine: "Protect the yajna with Vishwamitra",
    objective: "Travel with Vishwamitra, face the forest battles, protect the yajna, and receive divine-weapon instruction.",
    encounter: "Tataka, Maricha, and Subahu",
    synopsis: "Rama and Lakshmana accompany Vishwamitra, confront Tataka, Maricha, and Subahu, protect the yajna, receive divine weapons, and witness Ahalya's liberation.",
    gameplay: "First major battles, supernatural weapons, and combat progression.",
    targetDuration: "3–4 hours",
  },
  {
    name: "The Swayamvara",
    region: "Mithila",
    landscape: "temple",
    chapterLine: "Witness Rama and Sita's meeting",
    objective: "Explore Mithila, meet King Janaka, and witness the Shiva's bow ceremony and royal weddings.",
    encounter: null,
    synopsis: "In King Janaka's assembly in Mithila, Rama and Sita meet around the ceremonial bow of Shiva; the royal wedding ceremonies follow.",
    gameplay: "Royal exploration, character interaction, cinematic events, and narrative development.",
    targetDuration: "2–3 hours",
  },
  {
    name: "The Fourteen-Year Exile",
    region: "Ayodhya to Panchavati",
    landscape: "forest",
    chapterLine: "Follow Rama into forest exile",
    objective: "Travel through the wilderness with Sita and Lakshmana, survive the forest, and reach Panchavati.",
    encounter: "Shurpanakha and Rakshasa encounters",
    synopsis: "Kaikeyi's demands lead to Rama's fourteen-year exile. Dasharatha dies, Bharata honors Rama, and the forest journey reaches Panchavati and Shurpanakha.",
    gameplay: "Wilderness exploration, survival, Rakshasa encounters, and advanced traversal.",
    targetDuration: "4–5 hours",
  },
  {
    name: "The Abduction of Sita",
    region: "Panchavati and the Southern Wilderness",
    landscape: "forest",
    chapterLine: "Search south after the abduction",
    objective: "Uncover the golden deer's deception, pursue Ravana, and follow the trail south with Jatayu's message.",
    encounter: "Maricha's deception and Ravana's abduction",
    synopsis: "The golden deer is Maricha's deception. Ravana abducts Sita, Jatayu resists, and Kabandha and Shabari guide Rama and Lakshmana south.",
    gameplay: "Pursuit, combat, exploration, and emotional cinematic sequences.",
    targetDuration: "3–4 hours",
  },
  {
    name: "The Alliance of Kishkindha",
    region: "Kishkindha",
    landscape: "highlands",
    chapterLine: "Form the Kishkindha alliance",
    objective: "Meet Hanuman, understand Sugriva's exile, resolve the conflict with Vali, and form the Vanara alliance.",
    encounter: "Vali",
    synopsis: "Rama meets Hanuman and joins Sugriva's cause. Vali is defeated and the Vanara alliance forms, with the episode's ethical complexity treated thoughtfully.",
    gameplay: "Companion combat, mountain traversal, faction interactions, and major encounters.",
    targetDuration: "4–5 hours",
  },
  {
    name: "The Search for Sita",
    region: "Southern Coast and Lanka",
    landscape: "battlefield",
    chapterLine: "Journey to Lanka as Hanuman",
    objective: "Play as Hanuman, cross the ocean, infiltrate Lanka, find Sita, and return with her message.",
    encounter: "Surasa, Simhika, and Lanka's guards",
    synopsis: "Guided by Sampati, Hanuman crosses the ocean, faces Surasa and Simhika, infiltrates Lanka, finds Sita in Ashoka Vatika, and returns with her message.",
    gameplay: "Playable Hanuman, supernatural traversal, stealth, and powerful melee combat.",
    targetDuration: "4–6 hours",
  },
  {
    name: "The Bridge to Lanka",
    region: "Southern Coast",
    landscape: "highlands",
    chapterLine: "Prepare the bridge and allied army",
    objective: "Welcome Vibhishana, seek the ocean deity's aid, and help Nala lead the construction of Rama Setu.",
    encounter: null,
    synopsis: "Vibhishana joins Rama, the ocean deity episode unfolds, and Nala leads the construction of Rama Setu as the allies prepare for war.",
    gameplay: "Army preparation, coastal exploration, companion missions, and equipment upgrades.",
    targetDuration: "3–4 hours",
  },
  {
    name: "The Great War of Lanka",
    region: "Lanka",
    landscape: "battlefield",
    chapterLine: "Fight the Lanka campaign",
    objective: "Battle Lanka's commanders, aid Lakshmana and Hanuman, receive Agastya's guidance, and confront Ravana.",
    encounter: "Ravana",
    synopsis: "The war brings Indrajit and Kumbhakarna, Lakshmana's injury and Hanuman's Sanjeevani journey, then Agastya's Aditya Hridayam before Rama confronts Ravana.",
    gameplay: "Large-scale warfare, multiple playable characters, celestial weapons, and multi-phase boss battles.",
    targetDuration: "8–12 hours",
  },
  {
    name: "The Return of Rama",
    region: "Ayodhya and Valmiki's Hermitage",
    landscape: "kingdom",
    chapterLine: "Return to Ayodhya and remember",
    objective: "Present Rama's return and coronation, Rama Rajya, and the selected traditional epilogue.",
    encounter: null,
    synopsis: "Rama returns to Ayodhya and is crowned. Rama Rajya, Valmiki's hermitage, Lava and Kusha lead into Sita's return to Mother Earth and Rama's divine departure.",
    gameplay: "Narrative exploration, royal responsibilities, selected encounters, and an emotional epilogue.",
    targetDuration: "2–5 hours",
  },
] as const satisfies readonly Chapter[];

export const encyclopedia = [
  {
    name: "Rama",
    category: "Character",
    description: "Prince of Ayodhya whose journey is central to this adaptation.",
    tradition: "Ramayana traditions vary by region and retelling",
  },
  {
    name: "Sita",
    category: "Character",
    description: "A central character with dignity, agency, and meaningful narrative presence.",
    tradition: "Ramayana traditions vary by region and retelling",
  },
  {
    name: "Hanuman",
    category: "Character",
    description: "A devoted ally whose strength and ocean crossing are central to the search for Sita.",
    tradition: "Ramayana tradition",
  },
  {
    name: "Vanaras",
    category: "People",
    description: "Allies of Rama in the campaign; visual interpretations differ across traditions.",
    tradition: "Ramayana tradition",
  },
  {
    name: "Astras",
    category: "Weapons",
    description: "Celestial weapons with narrative context and restrictions in this adaptation.",
    tradition: "Indian epic literature",
  },
  {
    name: "Uttara Kanda",
    category: "Text",
    description: "Presented as the selected traditional epilogue, while noting that Ramayana traditions differ.",
    tradition: "Ramayana traditions vary",
  },
];
