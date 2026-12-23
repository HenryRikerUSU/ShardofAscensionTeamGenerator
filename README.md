#Background info (you probably already know this if you're using the program as intended):

[Shard of Ascension](https://www.youtube.com/watch?v=EjmGrSQpVSI) is a Forge map in Halo Infinite created by the incredible MadmanEpic. It's a phenomenal canon-compliant experience involving racing a Banished AI for control of a Domain access point on Halo debris falling into Thotael and it's up there with SPV3 and New Covenant as one of my favourite fanmade Halo experiences. It requires competent teamwork, and, as far as I know, has never been beaten by a team of fewer than 4 players. Go try it for yourself at least once before using this program--it's free!

The hardest part of the level is, appropriately, the ending. The *second*-hardest part is the part with which this program is intended to assist. Once you've learned how to use the Banished's own missiles to take down their defenses, you are immediately presented by a seemingly impassible chasm with a shielded door on the far side. There are two control rooms overlooking the chasm that can be teleported into from either side but can only return players to areas they have visited before. Each control room can teleport terrain pieces into the chasm to facilitate its crossing, but in order to disable the shield on the far side, terrain pieces from both control rooms are required. To make matters worse, teleporting more than three terrain pieces into the chasm at once causes the oldest of the pieces to teleport away. You need a minimum of 12 terrain pieces to cross the chasm, which means that you will inevitably find yourself with players in both control rooms while one or more players are stranded floating in the middle of the chasm on teleported bridges.

The only way I've ever seen this puzzle successfully beaten is by separating your team into three smaller teams. One team crosses the chasm at a time, while the other two assist them from the control rooms.

#Design constraints:

Each of the three teams needs (in rough order of priority):
an operator, who can navigate the chasm and communicate with the other operator and wheelman
a hero, who can keep the operator alive
a wheelman, who can navigate the chasm
a gunner, who can work with the wheelman to destroy chasm defenses

Obviously, most players will have multiple roles, but not all of those roles are compatible. I, for instance, am almost always cast by this program as both wheelman and operator, but my brother, who is both a skilled wheelman and gunner, cannot do both, as they need* to be done at the same time.

*in situations where you have fewer than 6 players, one player may be forced to do both of these at once, but he's gotta be *really* good at the game.

The difficulty of this level means that it will almost certainly take you multiple attempts, and the tragic reality of post-Obama life is that telling your boss "I need to take the day off to play Halo with my friends" gets you fired. As such, the list of people you'll be playing with will be different each time you play, because some people can't make it. You'll have to rearrange your teams for this encounter. I built this tool to do that intelligently.

#Issues and warnings:

I built this on a whim to assist my own buddies with the level, and so I pretty much worked on it until the *very* moment that it worked well enough for us and then no further. As such, there are some *major* issues that I never bothered to patch, presented below in approximate order from most to least important:

1. Unique initials. This program refers to players using only the first initial of their username. If two of your players have the same initial, things will break. This wasn't an issue for us, as the only two in our group with the same initial were [Price](https://raid.report/pc/4611686018483153931) and [plex](https://www.henryriker.com/speedrun-times#3), so we simply used a lowercase 'p' for plex because that's how he spells it anyway. This works, because 'P' amd 'p' are distinct chars.

The other workaround for this, of course, is trivial: just append a number or something to one of the offending players. They're just strings; it's not like the program's lookin' you up on wort.gg or nuthin'.

2. Unfinished cases in the logic. If fewer than two of your three best bridgebuilders are among your three best gunners, the code just doesn't work. Sorry!

3. Player count. This code is intended to work for parties of 6 to 9 players. MadmanEpic recommends (and I agree) not attempting this map with fewer than 6 players. There are only three Warthogs available, so I'm not sure what strategies should be used for groups of 10 or more players. It would probably involve also documenting the parkour skill of your players.

For all I know, the code might actually give good teams for groups of 5-3. But it's not meant to.

#Example use:

Upon launch, the program prompts the user to input the names of all the players in their group. Ensure that no two share an initial, and type "done" instead of a name when you are finished. The player names I'll use, for example, are Henry, Tony, hut, Iron, Delta, Price, waro, and plex. Note that the duplicate hs and ps are acceptable because in each case only one is capitalized.

Next, the code prompts the user to rank the players' ability to drive a Warthog by typing in their first initials in order. I type "HDTwhpPI", indicating to the code that I am the best driver in the group, Delta is second-best, and so on.

Next, it asks for Warthog gunner skill. This is considered *only* in the context of "who is most capable of destroying enemies from inside a Warthog. The computer does not differentiate whether that damage is done via turret, pistol, or grenade. One of my group, Tony, has a fantastic ability to lob grenades over walls and hit targets she can't see, and so I actually list her *before* [Delta](https://www.youtube.com/watch?v=ebIRBog4eno), the best Warthog chaingunner I know: 'TDIwPphH'.

Next I am prompted to list the players by their ability to build the chasm-crossing maze. Keep in mind that the trait that makes for a good mazebuilder (operator) are the ability to communicate about where things need to go and the ability to think though decisions before making them. I enter 'hIDHPwTp'.

Finally, the program asks you to organize the players by lethality. Extremely lethal players are more likely to end up on the team of 2, as they can guard their teammate without needing help. I enter 'wDpIhTHP'.

The code does some thinking, and returns three teams. It separates Iron, Delta, and hut, as they're the best communicators and that's the hardest part of the puzzle. It realizes that [waro](https://www.henryriker.com/speedrun-times#Reach) will not be building the bridge himself, and constitutes a hyperlethal defense force, and therefore marks him for the requisite team of 2. It also sees that Price, who isn't great at Halo, will have a hard time guarding his team's bridgebuilder alone, and therefore assigns him plex as a teammate, as plex is the 2nd-best player (after waro) that will not be building the bridge. Finally, it recognizes hut's relative weakness in a Warthog and therefore puts him on a team with the two best 'hog players, Tony and I. It has one more decision to make, and it makes it based on wheelman skill: Delta is a weaker bridgebuilder than Iron, and so waro, a better driver than either Price or plex, is assigned to him, so that hopefully waro can react quickly to road hazards that Delta is more likely to inadvertently cause than Iron.

The final teams are:
Eagle: waro and Iron
Falcon: Price, plex, and Delta
Hawk: Tony, hut, and myself

The names are arbitrary, but you have your teams! This would've been a whole discussion (and argument, even) to figure out on your own, but with my automated process, it's happened in less than three minutes.
