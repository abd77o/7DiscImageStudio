# If it does not burn

## What the status bar is telling you

The bottom line names the media the **drive** reports, taken from MMC `GET CONFIGURATION` (the *current profile*).
That is the drive's own answer, not a guess by this program.

| Message | What is in the drive | What to do |
|---|---|---|
| `Ready` | a blank CD-R / CD-RW | good — run a test write, then burn |
| `media is CD-ROM (0x0008): need a blank CD-R/RW` | a pressed CD (music or software) | it can never be written to; use a blank CD-R |
| `media is DVD-ROM (0x0010): need a blank CD-R/RW` | a pressed DVD — **or a DVD-R/DVD+R that has already been written and finalised** | see below |
| `media is DVD-R (0x0011)` / `DVD+R (0x001B)` / `DVD-RW (0x0014)` | recordable **DVD** media | this build writes **CD only**: raw Disc-At-Once does not exist on DVD |
| `media is not CD-R/CD-RW (profile 0x....)` | a profile not in the table (HD DVD, Blu-ray, …) | CD-R / CD-RW only |
| `drive not ready (no disc?)` | no disc, tray open, or the drive has not spun up | close the tray, press the refresh arrow next to the drive name |
| `disc is not blank` | a CD-RW that already holds a session | erase it, or use a fresh disc — DAO cannot be resumed |

**The classic trap:** a DVD-R that has been burned once and finalised stops reporting itself as `DVD-R` and starts
reporting `DVD-ROM`. That is why a disc with files on it shows the DVD-ROM profile even though it is physically a
recordable DVD. It is finished: it cannot be appended to, and it is not CD media anyway.

**Is your drive a writer at all?** Windows calls a read-only unit *CD Drive* or *DVD Drive*; a writer shows up as
**CD-RW Drive** or **DVD±RW Drive** in *This PC*. A read-only drive will never reach `Ready` with a blank CD-R.
## The usual checklist

1. **Run as Administrator** (the exe asks for it; a "access denied" message in the status bar means it was not elevated).
2. **Test write does not burn anything.** It only simulates. After one successful test write the *Test write*
   switch turns off by itself; then press **Burn disc**.
3. **"This drive does not support test write"** (common on newer drives): press **Unlock real burn** in the bottom bar
   (or Advanced -> *Skip the test-write requirement*) and burn a spare blank CD-R.
4. Use a **blank CD-R** (not DVD, not a used disc) and a lower speed (4x or 8x) first.
5. Press **Open burn log** (appears after an error; also in Advanced). `burn_log.txt` next to the exe lists every
   command sent to the drive and the drive's decoded answer, e.g.

       +   120ms  MODE SELECT(10)  ...  -> FAILED status=02 : Illegal request: invalid field in parameter list (05/26/00)

   Attach this file when reporting a problem.

Typical messages: `Not ready: medium not present (02/3A/00)` = no disc; `Illegal request: illegal mode for this
track (05/64/00)` or `invalid field in CDB (05/24/00)` = the drive rejected the raw-DAO setup (tell us your drive model);
`Medium error: write error (03/0C/00)` = bad disc or speed too high.
