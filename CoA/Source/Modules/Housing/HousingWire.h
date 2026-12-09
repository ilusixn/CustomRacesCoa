#ifndef ESTERIA_HOUSING_WIRE_H
#define ESTERIA_HOUSING_WIRE_H

#include <cstdint>

// Shared between the client (CoA64 CoA/Source/Modules/Housing/HousingWire.h) and the server
// (full note: docs/2026-12-09-housing.md W-1)
namespace EsteriaHousingWire
{
    inline constexpr uint16_t Proto = 18;

    inline constexpr uint32_t CMSG_HELLO = 0x533;
    inline constexpr uint32_t SMSG_HELLO = 0x781;
    inline constexpr uint32_t CMSG_CATALOG = 0x534;
    inline constexpr uint32_t SMSG_CATALOG = 0x782;
    inline constexpr uint32_t CMSG_EDIT = 0x535;
    inline constexpr uint32_t SMSG_EDIT_ACK = 0x783;
    inline constexpr uint32_t CMSG_ENTER = 0x536;
    inline constexpr uint32_t SMSG_STATE = 0x784;
    inline constexpr uint32_t CMSG_ACTION = 0x537;
    inline constexpr uint32_t SMSG_PLOT = 0x785;
    inline constexpr uint32_t SMSG_LAYOUT = 0x786;
    inline constexpr uint32_t SMSG_NEIGHBORHOOD = 0x787;
    inline constexpr uint32_t SMSG_COMMERCE = 0x788;

    inline constexpr uint16_t CatalogPageSize = 50;
    inline constexpr uint16_t MaxStateEntries = 5000; // the largest decor budget

    enum Op : uint8_t
    {
        OpPlace = 1,
        OpMove = 2,
        OpRemove = 3,
    };

    enum EnterAction : uint8_t
    {
        EnterSync = 0,
        EnterLeave = 1,
    };

    enum Action : uint8_t
    {
        ActionBuyPlot = 1,             // house(u32, 0: build a new one): put a house on the viewed plot
        ActionEnterPlot = 2,
        ActionAddRoom = 3,
        ActionRemoveRoom = 4, // the newest room
        ActionRoomStyle = 5,  // room(u8) part(u8: 1 walls 2 floor 3 ceiling) theme(u32)
        ActionRoomCeiling = 6, // room(u8) hidden(u8)
        ActionStairsUp = 7,   // room(u8): a stairwell's top becomes another stairwell, with a new top above
        ActionBuyDecor = 8,   // decorId(u32) count(u16): the catalog's price each, into storage
        ActionUpgrade = 9,    // what(u8 Upgrade): buy the house's next floor or decor budget step
        ActionPlotStyle = 10, // style(u32): rebuild your plot's house in another exterior style
        ActionPlotPlace = 11, // dx dy dz(f32 yd) turnDegrees(f32) scale(f32): where the house stands on your plot, from its spot
        ActionNeighborhood = 12,       // neighborhood(u32, 0: the one you are in, else yours): send me SMSG_NEIGHBORHOOD
        ActionTravelNeighborhood = 13, // neighborhood(u32, 0 yours): go to its entry, from anywhere travel is allowed
        ActionTravelBack = 14,         // leave the neighborhood for where you came from
        ActionTravelPlot = 15,         // neighborhood(u32) plot(u16, 1-based): go to that plot, beside its cornerstone
        ActionHouseAccess = 16,        // house(u32) access(u8 Access bits): who may visit it; visitors who no longer may leave
        ActionPlotFixture = 17,        // type(u8 FixtureType) component(u32, 0: the style's default): swap a part of your house
        ActionPlotSpot = 18,           // spot(u8) type(u8): what stands on one of your house's wall or roof spots
        ActionFavorite = 19,           // house(u32) neighborhood(u32) on(u8)
        ActionInvite = 20,             // neighborhood(u32) name(string): that character's account may come in and buy plots
        ActionUninvite = 21,           // neighborhood(u32) account(u32)
        ActionHoodMap = 22,            // neighborhood(u32) map(u8): move it to the other map
        ActionBuyGuildHood = 23,       // map(u8): the Guild Master buys a guild neighborhood from the guild bank
        ActionGuildRights = 24,        // rank(u8, 1-9) rights(u8 Right bits): the Guild Master sets a rank's rights
        ActionMoveOut = 25,            // take your house off the viewed plot (it is saved)
        ActionEnterHouse = 26,         // house(u32): go into one of your houses
        ActionCommerce = 27,           // text(string): a shop or commission command, tab-separated
    };

    // What a player may do in a neighborhood (SMSG_NEIGHBORHOOD rights, guild rank rights).
    enum Right : uint8_t
    {
        RightBuy = 1,    // buy plots
        RightInvite = 2, // invite others in
        RightManage = 4, // move it to the other map
    };

    // Which of the spot types a wall or roof spot takes (SMSG_PLOT spots).
    enum SpotAccepts : uint8_t
    {
        SpotDormer = 1,
        SpotTower = 2,
        SpotChimney = 4,
    };

    // The parts of a house exterior an owner may swap (retail ExteriorComponentType).
    enum FixtureType : uint8_t
    {
        FixtureBase = 9, // the walls
        FixtureRoof = 10,
        FixtureDoor = 11,
        FixtureWindow = 12,
        FixtureDormer = 14, // on a roof spot
        FixtureTower = 15,  // on a wall or roof spot
        FixtureChimney = 16, // on a roof spot
    };

    // Who may go into a house besides its owner (housing_permission.scope n is bit 1 << n).
    enum Access : uint8_t
    {
        AccessEveryone = 1 << 0,
        AccessFriends = 1 << 1, // the owner's friends (any of the owner's characters)
        AccessGuild = 1 << 2,   // members of a guild one of the owner's characters is in
        AccessParty = 1 << 4,   // grouped with the owner; a new house's only setting
    };

    inline constexpr uint32_t StairsDownBase = 1000;

    enum Upgrade : uint8_t
    {
        UpgradeFloors = 1, // one more floor above the ground, 4 to 15
        UpgradeDecor = 2,  // the decor budget, 200 to 5000 in steps of 100
        UpgradeRooms = 3,  // the room limit, the realm's base (16) to 64 in steps of 4
    };

    enum PlotStatus : uint8_t
    {
        PlotForSale = 0,
        PlotYours = 1,
        PlotVisitable = 2, // someone's, and you may go in (its Access lets you)
        PlotPrivate = 3,
    };

    enum Where : uint8_t
    {
        WhereAway = 0,
        WhereNeighborhood = 1,
        WhereHouse = 2,
    };

    enum Result : uint8_t
    {
        Ok = 0,
        Disabled = 1,
        NotInHouse = 2,
        NoPermission = 3,
        DuplicateSeq = 4,
        StaleRevision = 5,
        UnknownDecor = 6,
        NoneLeft = 7,
        UnknownPlacement = 8,
        OutOfBounds = 9,
        BadTransform = 10,
        OverBudget = 11,
        RateLimited = 12,
        Internal = 13,
        BadOp = 14,
        ShopHasStock = 15, // removing a shop (merchant, case, shelf, rack, counter) that still has items for sale
    };

    enum Category : uint8_t
    {
        CategoryMisc = 0,
        CategoryFurniture = 1,
        CategoryAccents = 2,
        CategoryLighting = 3,
        CategoryNature = 4,
        CategoryStructural = 5,
    };

    enum Surface : uint8_t
    {
        SurfaceFloor = 0,
        SurfaceWall = 1,
        SurfaceCeiling = 2,
        SurfaceOnDecor = 3,
    };
}

#endif
