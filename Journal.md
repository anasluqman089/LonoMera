---
title: "LonoMera"
github: ""
description: "A custom mini digital camera that is inspired by the Kodak Charmera. It uses a small ESP32 S3 Mini 1u and an OV2640 camera"
created_at: "2026-12-03"
total_time: "2h 18m"
---

# December 8, 2026: Entry 1 - PCB design

_Hello everyone!_

![](https://fabricate.hackclub-assets.com/6608a614e5118c65004fa5e4630b61f5342bfaabad80aa25e692bead40447fe4/image-png/image.png)

Today I have designed the PCB! So it will be using a XIAO ESP32 S3 Plus module and an Ov2640 with M12 lens. When a picture is captured it will be saved on the microSD but for exporting, I decided to make the camera also a pen drive! When connected on USB-C, it will activated the Pen drive mode and you can export it.

At first I want to use an ESP32 S3 Mini-1U but beacause the PCB size is small and everytime I redesign it there is always not enough space. So I decided to use a XIAO ESP32 S3 Sense but If I use the Sense module it will be thick an this designed is inspired by the Kodak Charmera so if it thick it will not be the same, so I use the Plus module but some sacrificed need to be made, because there is not enough pin, I need cut some pin up like PWDN and RST pin on the camera and CS on the MicroSD card.

![](https://fabricate.hackclub-assets.com/4a4c7b34e4dd1c35ca43781ba64c1f44b3fdcaf11e26ddc3a37787cd0308b3f2/image-png/image.png)

![](https://fabricate.hackclub-assets.com/07f701477de1a80701315e38e8ed5cba25e0a0884ec98303afe425034990aff7/image-png/image.png)
It will be using AP2127K-2.8 to drop down 3.3V to 2.8V and AP2127K-1.2 to drop down 3.3V to 1.2V for the camera

![](https://fabricate.hackclub-assets.com/54c130d2ce9dfd5e0cc73ee47a5b45e9c47bc214a0c0bbcf58febd36bfff6de6/image-png/image.png)
It will have a MicroSD card storage and an adressable LED. 

![](https://fabricate.hackclub-assets.com/265771ca60191cddb3f611f1a2956296cbad5943eb9373375e0e72190ce186c9/image-png/image.png)

![](https://fabricate.hackclub-assets.com/052e74ac8d6e3c8a9a363b8492af5e53b7adc5ee5e942fb66bcec5d936e7c3e5/image-png/image.png)

**Total time spent: 1h 30m**

# December 9, 2026: Entry 2 - CAD

_Hello everyone!_

![](https://fabricate.hackclub-assets.com/3e35fde9fd2e5001379a84b660a619181e51a0afeca46d89a2004d77941421c1/image-png/image.png)

I have finished with the enclosure! So it's mostly like the Kodak Charmera but with a bit of redesigned. As you know it didnt have a screen so the back only is plain 

![](https://fabricate.hackclub-assets.com/ed5449bad99c4dbd9ee4fcd038fcedfde7136b88026637fed554d6d24f4ddba6/image-png/image.png)

There is a small button on top 

![](https://fabricate.hackclub-assets.com/8204b07df5c8c629ebea64fbef42adc8ccfa52c5a7e90cfd87ab088161267580/image-png/image.png)

and that is all for me today!

**Total time spent: 48m**
