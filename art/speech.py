# What Agent Sculder says, a bubble at a time (\n starts a new line, ^ switches to the big letters and back; a blank line
# between sentences). Packed onto the FX chip by make_art.py, in this order: the game asks for them by number (see talk()
# in the game): each case's briefing is 3 bubbles, from bubble 3 x the case.
SPEECH = [
    "I'M AGENT\nSCULDER, FBI.\n\nBIGFOOT AND A UFO\nWERE RECENTLY\nSPOTTED IN\nTHIS AREA.",                                   # 0  case 1
    "IF YOU STAY STILL\nYOU MAY JUST\nGET A SHOT AT\nSEEING ONE.",                                                                # 1
    "^3 PHOTOS\n^IS ALL WE HAVE.\n\nI... USED THE\nREST ON A SELFIE\nFOR MY NEW\nBADGE.",                # 2
    "GOOD WORK, KID.\n\nNOW, THE LAKE.",                                                                 # 3  case 2
    "NESSIE SWIMS IN\nIT, AND MOTHMAN\nHAUNTS THE SHORE.",                                               # 4
    "YOU ONLY HAVE\n^2 PHOTOS\n^THIS TIME.\n\nI... THOUGHT I\nSAW A GHOST IN\nTHE VAN.",                 # 5
    "THE UFO YOU SAW\nCRASHED NEARBY.\n\nITS PILOT IS\nHIDING SOMEWHERE\nAROUND THE WRECK.",              # 6  case 3
    "YOU ONLY HAVE\n^1 PHOTO\n^THIS TIME.\n\nI... DROPPED THE\nFILM IN THE LAKE.",                       # 7
    "DON'T ASK.",                                                                                        # 8
    "THE BUREAU WON'T\nBUY THESE PHOTOS.\n\nGO HOME, ROOKIE.\n\n^CASE\nCLOSED.",                        # 9  a case closed
    "NOTHING ON FILM.\n\nA NEW LOW, EVEN\nFOR THE BUREAU.\n\n^CASE\nCLOSED.",                           # 10 a case closed with nothing on film
    "ALL THREE CASES\nCRACKED.\n\nTHE BUREAU OWES\nYOU ONE, ROOKIE.",                                   # 11 all three cracked
    "NOW, ABOUT THAT\nSELFIE...",                                                                        # 12
]
