# Retail race notes (2026-11-23)

Long-form notes moved out of `WoW/Common/ComponentCore/RetailRace.cpp`.

## Boots on retail bodies

Retail "collection" foot pieces hang on attachments 54-57. Up to now `FitLowerAttachments` re-seated every one of them on
the foot sockets 47 (left) / 48 (right) with `SetAttachmentFrame`. That uses the foot bone's frame, not the socket's own
orientation, so on bodies whose own foot socket was fine the boots turned sideways (player reports, Nov 2026).

CoA Custom 2.0.3 ("Boots no longer turn sideways on some models") changed the rule in its exe: a piece is only moved when
its own socket is missing or sits above 60% of the head height, where the head height is the helm socket's z, clamped to
1.52-3.04 (1.9 without a helm socket). We use the same threshold. Pieces above it are dropped (the body geometry already
draws the boots); pieces below it stay on their own socket.

## Elf ears (`PaintElfEars`)

The `.ear` file (EsteriaWoW/tools/human_elf_ears.py) is `HEAR`, u16 x, y, w, h, u16 n, n * (u16 x, y) tone samples, then
w*h RGBA texels: rgb is detail relative to skin (128 = 1.0), alpha is coverage. The samples are the head skin around the ear
opening, so the ears match the skin they join for every face and skin colour.

## Two Forms commit

After a Worgen or Dracthyr is created the client commits both forms with CMSG_ESTERIA_FORM_LOOK. The new character's GUID
is not in SMSG_CHAR_CREATE, so the commit waits for the next character list and finds the character by name, race and sex.
The server answers with SMSG_ESTERIA_FORM_LOOK_ACK; without one the commit is resent a few times and then dropped (the
character keeps the active form's look and defaults for the other).
