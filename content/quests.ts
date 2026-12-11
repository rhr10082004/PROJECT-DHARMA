export type Quest = {
  id: string;
  title: string;
  description: string;
  region: string;
  type: "main" | "side" | "exploration" | "character";
  prerequisites: string[];
  objectives: string[];
  reward: string;
};

export const quests: Quest[] = [
  {
    id: "rama-birth",
    title: "The Birth of Rama",
    description: "Follow King Dasharatha's four sons from their birth through royal education and training in Ayodhya.",
    region: "Ayodhya",
    type: "main",
    prerequisites: [],
    objectives: ["Explore Ayodhya", "Train in archery and swordplay", "Learn movement and fundamental combat"],
    reward: "Royal combat training",
  },
  {
    id: "warriors-journey",
    title: "The Warrior's Journey",
    description: "Travel with Vishwamitra, protect the yajna, and encounter the forest's major threats.",
    region: "Sacred Forests",
    type: "main",
    prerequisites: ["rama-birth"],
    objectives: ["Face Tataka", "Defeat Maricha and Subahu", "Protect the yajna", "Receive divine weapons", "Witness Ahalya's liberation"],
    reward: "Divine-weapon instruction",
  },
  {
    id: "swayamvara",
    title: "The Swayamvara",
    description: "Explore Mithila, meet King Janaka, and witness Rama and Sita's story unfold around Shiva's bow.",
    region: "Mithila",
    type: "main",
    prerequisites: ["warriors-journey"],
    objectives: ["Explore Mithila", "Meet Sita and King Janaka", "Witness the bow ceremony and royal weddings"],
    reward: "Story progression",
  },
  {
    id: "fourteen-year-exile",
    title: "The Fourteen-Year Exile",
    description: "Follow Kaikeyi's demands into exile, then journey through the forest toward Panchavati.",
    region: "Ayodhya to Panchavati",
    type: "main",
    prerequisites: ["swayamvara"],
    objectives: ["Begin the fourteen-year exile", "Honor Bharata's devotion", "Survive the wilderness", "Reach Panchavati and face Shurpanakha"],
    reward: "Advanced traversal training",
  },
  {
    id: "abduction-of-sita",
    title: "The Abduction of Sita",
    description: "Uncover Maricha's deception, witness Jatayu's resistance, and follow the trail south.",
    region: "Panchavati and the Southern Wilderness",
    type: "main",
    prerequisites: ["fourteen-year-exile"],
    objectives: ["Pursue the golden deer", "Face Maricha's deception", "Witness Jatayu's sacrifice", "Meet Kabandha and Shabari"],
    reward: "Story progression",
  },
  {
    id: "alliance-of-kishkindha",
    title: "The Alliance of Kishkindha",
    description: "Meet Hanuman, understand Sugriva's exile, and form the Vanara alliance.",
    region: "Kishkindha",
    type: "main",
    prerequisites: ["abduction-of-sita"],
    objectives: ["Meet Hanuman", "Hear Sugriva's claim", "Resolve the conflict with Vali", "Form the alliance"],
    reward: "Vanara allies",
  },
  {
    id: "search-for-sita",
    title: "The Search for Sita",
    description: "Play as Hanuman on the journey from Sampati's revelation to Sita in Ashoka Vatika.",
    region: "Southern Coast and Lanka",
    type: "main",
    prerequisites: ["alliance-of-kishkindha"],
    objectives: ["Meet Sampati", "Cross the ocean", "Face Surasa and Simhika", "Infiltrate Lanka", "Find Sita and return with her message"],
    reward: "Hanuman sequence",
  },
  {
    id: "bridge-to-lanka",
    title: "The Bridge to Lanka",
    description: "Welcome Vibhishana, seek the ocean deity's aid, and help Nala build Rama Setu.",
    region: "Southern Coast",
    type: "main",
    prerequisites: ["search-for-sita"],
    objectives: ["Welcome Vibhishana", "Seek the ocean deity's aid", "Support Nala's bridge construction", "Prepare the allied army"],
    reward: "Army and equipment preparation",
  },
  {
    id: "great-war-of-lanka",
    title: "The Great War of Lanka",
    description: "Fight Lanka's commanders, support Lakshmana and Hanuman, and confront Ravana.",
    region: "Lanka",
    type: "main",
    prerequisites: ["bridge-to-lanka"],
    objectives: ["Face Indrajit and Kumbhakarna", "Support Lakshmana after his injury", "Join Hanuman's Sanjeevani journey", "Receive Agastya's Aditya Hridayam", "Confront Ravana"],
    reward: "Campaign climax",
  },
  {
    id: "return-of-rama",
    title: "The Return of Rama",
    description: "Present Rama's return and coronation, Rama Rajya, and the selected traditional epilogue.",
    region: "Ayodhya and Valmiki's Hermitage",
    type: "main",
    prerequisites: ["great-war-of-lanka"],
    objectives: ["Return to Ayodhya", "Witness Rama's coronation and Rama Rajya", "Visit Valmiki's hermitage", "Meet Lava and Kusha", "Present Sita's return to Mother Earth and Rama's divine departure"],
    reward: "Campaign conclusion",
  },
];
