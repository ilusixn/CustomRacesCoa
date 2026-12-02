# Skinshifter (client side)

`addon/SkinCollection` goes into the client's `Interface/AddOns`. It ships with the client like
`Ascension_Subclass`: it stays idle unless the character is a Skinshifter, so it does nothing on a server
without the Skinshifter module.

The client code for the class (class 33, its spec tabs, pack-race skins, spellbook size and sort, portrait icons,
aura end times and Root Walk collision) is built into this branch. The server module lives in the
`skinshifter` branch of stefanw1337/azerothcore-wotlk-coa.
