# E-Mulight

E-Mulight is an interactive research prototype that explores how algorithmically generated music and lighting can support emotion regulation. It combines Arduino sensor input, a Max/MSP patch for real-time interaction and composition, and Python notebooks for data collection and evaluation.

[Demo video](Video_Ximeng.mp4) · [Research report](Affective_Algorithmic_Composition_and_Lighting__A_Emotional_Regulation_System_Ximeng.pdf) · [Project blog](Blog_Ximeng.pdf)

## Repository layout

| Component | Contents |
| --- | --- |
| [Arduino](Code_Ximeng/Arduino_Sensor_Potentiometers) | Firmware that reads galvanic skin response (GSR), temperature, and three potentiometers and streams the readings over serial. |
| [Max/MSP](Code_Ximeng/MaxMSP_%20A_Emotional%20Regulation_System) | The interactive composition patch and its scale and harmony data files. |
| [Python analysis](Code_Ximeng/Python_Analyze%20the%20data) | Serial logging and evaluation notebooks, Python scripts, sample CSV files, and plots. |

## Run the interactive prototype

1. Open the [Arduino sketch](Code_Ximeng/Arduino_Sensor_Potentiometers/Arduino_Sensor_Potentiometers.ino) in the Arduino IDE. Wire the sensors and potentiometers according to the pin definitions in the sketch, select the board and port, and upload.
2. In the Arduino Serial Monitor, select **9600 baud** and check the output. Each space-separated line contains elapsed time in seconds, GSR, temperature, and the three potentiometer readings, in that order.
3. Close the Serial Monitor, open the [Max patch](Code_Ximeng/MaxMSP_%20A_Emotional%20Regulation_System/%20A%20Emotional%20Regulation%20System.maxpat), and select the Arduino's serial port in the patch. Keep the scale and harmony text files in the same folder as the patch.

## Explore the data

- Open [02_Evaluation.ipynb](Code_Ximeng/Python_Analyze%20the%20data/02_Evaluation.ipynb) in Jupyter and use the sample CSV files in the same directory to explore the analysis without connecting an Arduino.
- To collect new readings, open [01_serialReadSave.ipynb](Code_Ximeng/Python_Analyze%20the%20data/01_serialReadSave.ipynb), set the serial port to match your device, and use **9600 baud**. Close any other application connected to that port before starting the notebook.

If the PDFs or video appear as Git LFS pointer files in a local clone, install Git LFS and run `git lfs pull` from the repository root.
