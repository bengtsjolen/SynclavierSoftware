#!/bin/bash
SOFTWARE_FOLDER="$(pwd)"
AbleFldr="${SOFTWARE_FOLDER}/Able/"
SYNCLAVIER_BUILD="${SOFTWARE_FOLDER}/Build/"
XPLFolder="${SYNCLAVIER_BUILD}/XPL Build Products/"
DestFolder3="${XPLFolder}Synclavier3/"
DestFolderX="${XPLFolder}SynclavierX/"
XPLOptions="-q"
rtp="SYN-5.3"
rtpg="SYN-5.3g"
the_wo_img="W0 Disk Image.simg"

echo "SOFTWARE_FOLDER ${SOFTWARE_FOLDER}"
echo "XPLFolder ${XPLFolder}"
echo "DestFolder3 ${DestFolder3}"

. ${SOFTWARE_FOLDER}/Projects/AbleBrowser/Sync3Builder
