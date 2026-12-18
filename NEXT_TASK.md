# Next task

## 2026-12-18 | Forest integration

The UE 5.9 Win64 Development Editor build succeeded after installation of the .NET Framework 4.8 SDK and fixes to C++ naming and distance formatting. All five headless Unreal tests passed, including the forest checkpoint round trip. Asset import, navigation, gameplay and Windows packaging still need verification. Follow the [forest assembly and test route](docs/native-forest.md#assembly-and-test-route).

1. Follow the [native verification steps](README.md#native-verification). Check the first failing log under D:/GameDevelopment/BuildLogs. Use -CheckAyodhya for the additional city check.
2. Verify that the generated arrow and seven sounds import. Test spent quivers after loading, companion attacks behind cover and interruption of warning audio. Review the staging map at /Game/Dharma/Forest/L_TatakaTerrain. Check water depth, tree pivots, surface blending and collision along the southern path. Preserve authored levels.
3. Integrate licensed Rama, Lakshmana, Vishwamitra and Tataka rigs, animation, navigation and Sequencer in the chapter map. The grove centre is (0,7000) cm. Test entering, evading, staggering, retreating, dying, retrying and reloading after victory. Confirm both echo markers and one reward.
4. Record a timed chapter run and genuine captures before packaging to D:/GameBuilds/PROJECT_DHARMA/Shipping/. Shipping remains unverified.
