> [!IMPORTANT]
> The majority of the code for this project was generated using generative AI tools.

[Project Demo](https://www.youtube.com/shorts/CH8aFdgIK-Y/)

# Interactive physical r/place

This project is a physical version of Reddit's r/place, where different people can change individual pixels to create one shared piece of artwork. Instead of having users draw on a computer screen, our group wanted to make something people could interact with in person. We used an ESP32 and a 15x15 grid of individually addressable RGB LEDs, giving the board 225 pixels. Each LED has its own compartment to represent larger pixels similar to our online inspiration. 

## Setup Instructions

LED Grid: The display uses a 5V SK6812 ECO strip with 300 individually addressable LEDs, with 225 used for the 15 × 15 grid. Each LED can display its own color, allowing users to gradually build an image together. We tested the full roll with different colors and brightness levels before trying to fit it into the final layout. 

RFID Interaction: After the system turns on, a user taps an RFID card to start their turn. The ESP32 reads the card ID and checks whether that person can place another pixel. Since all BuffOne cards, or other RFID cards, have unique IDs, we can track the user IDs and give them cool down timers to limit LED placement. After placing one, the same card has a cooldown before it can be used again, preventing a single person from taking over the board. 

Choosing a Pixel: Two potentiometers select the X and Y coordinates. The selected LED flashes, so the user discerns their new pixel. A button cycles through a small color palette and confirms the selection, while the OLED screen provides instructions and feedback.  Additionally, after a user taps their card, their session is disconnected after 30 seconds of inactivity. After the user has chosen their position and coordinate, pressing and holding the button locks in their spot and starts their cool down timer.  

Saving the Artwork: We wanted the image to remain even after the board loses power. The firmware was designed to save the LED colors in the ESP32's memory so it would not need a computer or internet connection to remember the board.  

Physical Construction: The housing was designed in Onshape with an interior around 11.6 inches square however due to issues regarding printer bed size and printer availability, we switched to wood construction. We worked on interlocking particleboard dividers in CorelDRAW to separate the light from each pixel and then connected it with a frame of duct tape. 

## Files

| File | Responsibility |
| --- | --- |
| `FinalProject_rPlace.ino` | Main wrapper; loop and setup. |
| `HardwareAdapter.cpp/.h` | Component interaction and interface functions. |
| `LedGrid.h` | LED grid indexing. |
| `PlaceStateMachine.cpp/.h` | LED state management (r/place logic). |
| `Hardwarepins.h` | Default GPIO pins. |
| `ProjectConfig.h` | Hardcoded paramerts for interacion settings and LED grid settings. |

## Default Pins

| Function | GPIO |
| --- | ---: |
| LED strip | 4 |
| RFID Reader | 18, 23, 19, 27, 26 |
| OLED Screen | 21, 22 |
| Button | 32 |
| X, Y dials | 34, 35 |