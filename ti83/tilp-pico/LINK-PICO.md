# Raspberry Pi Pico W/2W version of DIY TI GrayLink Serial Cable

Using the Web Server library for the Pi Pico, a web page is used to display a log of the packets exchanged between a computer and the TI calculator.

Clone this repository, then add an auth.h with the credentials for your own router.  Compile the code and upload it to the Pi Pico W/2W.  Once up and running, find the IP address of the Pi Pico and load the web page into a browser using the address (ie http://192.168.1.103 ).  Depending on the router, you may be able to use http://picow instead of having to find out the IP address.

Note:  This is just a quick and dirty project.  It started out as only providing the GrayLink Serial Cable functionality.  But I was curious about the packets, so I added a packet log.  Note: The packet log is limited in size, so functions such as Make Backup and Dump Rom ( if using WebTILP ) will likely be too large to fit in the log.

I built this mostly on my own, but I did end up referencing the serial2ti83 GitHub project when my initial version failed to work.  Turned out I had to add one additional step in the sndByte() function.

