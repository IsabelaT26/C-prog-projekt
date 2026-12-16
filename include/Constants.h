#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string> //std::string

namespace constants
{
    // Constants
   	constexpr int gScreenWidth     { 640 };
   	constexpr int gScreenHeight    { 600 };
   	// PATH TO YOUR RESOURCE FOLDER 'resources', 'gResPath'
   	constexpr std::string gResPath { "./resources/" };
	// PATH'S TO ALL YOUR EXTERNAL RESOURCES using 'gResPath'
	const std::string background_str{gResPath + "images/backgroundImage.jpeg"};
	const std::string laser_img_str{gResPath + "/images/laser.png"};
    const std::string sample_str { gResPath + "sounds/sample.wav"};
}

#endif