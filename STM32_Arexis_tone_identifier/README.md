### STM32-Based Signal Identification, Inspired by Saab Arexis

This is a small project based on work I have done at university, which I have adapted to explore some of the basic signalprocessing principles relevant to Arexis. The project is purely conceptual and is a way for me to demonstrate my technical interests and how I could contribute to the work at Saab.

The program uses `main.c` together with `tone_classifier.c` to identify three low frequency test tones from a signal generator. The incoming signal is sampled using the microcontroller's ADC, and the Goertzel algorithm is used to analyse its frequency content. Depending on which tone is identified, a different LED lights up.

The program also removes DC offset, checks the signal strength and rejects signals that are too weak, distorted or difficult to classify.

Although this is a very simplified example, it demonstrates some of the basic concepts behind digital signal processing and signal identification.

I chose the STM32F407VG because I have previous experience working with STM32 microcontrollers and am comfortable developing software for them. I do not expect this particular microcontroller to be used in Arexis.