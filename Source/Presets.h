#pragma once
// mix%, decay s, preDelay ms, damping%, highCut Hz, lowCut Hz, size, width%, gate ms
struct Preset { const char* name; float v[9]; };
static const Preset factory[] = {
 {"Hall Bright",  {35,2.8f,25,40, 8000,120,1.20f,100,0}}, {"Hall Dark",    {35,3.2f,30,75, 4500,100,1.25f,100,0}},
 {"Room",         {25,0.9f, 8,45, 9000,150,0.60f, 85,0}}, {"Plate",        {30,1.8f, 5,20,12000,180,0.75f,110,0}},
 {"Spring",       {30,1.6f, 0,35, 5000,250,0.40f, 60,0}}, {"Church",       {40,6.0f,45,50, 7000, 90,1.60f,110,0}},
 {"Large Hall",   {35,4.5f,40,45, 8500,100,1.50f,115,0}}, {"Studio",       {20,1.1f,10,40,10000,140,0.80f, 90,0}},
 {"Vocal Plate",  {28,2.0f,35,30,11000,220,0.80f,105,0}}, {"Gated Reverb", {40,3.5f, 5,20,10000,150,1.00f,110,180}},
 {"Bright Vocal", {25,1.7f,40,15,14000,250,0.90f,100,0}}, {"Warm Vocal",   {27,1.9f,35,65, 6000,180,0.90f, 95,0}},
 {"Deep Space",   {50,12.0f,80,35,7500, 80,1.80f,140,0}}, {"Small Room",   {20,0.5f, 3,50, 8000,160,0.40f, 80,0}},
 {"Big Arena",    {38,5.5f,90,55, 6500,130,1.70f,130,0}}, {"Modern Pop",   {22,1.5f,55,30,12000,300,0.85f,120,0}},
 {"Wide Stereo",  {35,2.4f,20,35,11000,150,1.10f,150,0}}, {"Smooth Reverb",{32,3.0f,28,60, 7000,120,1.15f,105,0}},
 {"Short Reverb", {28,0.7f,10,35,10000,180,0.70f,100,0}}, {"Long Reverb",  {35,8.0f,35,45, 8000,110,1.40f,115,0}},
 {"Airy Reverb",  {30,3.4f,45,10,18000,450,1.20f,135,0}}, {"Vintage Plate",{32,2.3f,12,55, 6500,200,0.70f, 95,0}},
 {"Dark Chamber", {33,2.1f,18,85, 3500, 90,0.70f, 90,0}}, {"Epic Hall",    {45,9.0f,60,40, 9000,100,1.75f,135,0}},
 {"Clean Studio", {18,1.0f,15,25,14000,200,0.75f,100,0}} };
static const char* const paramIds[9] = { "mix","decay","predelay","damping","highcut","lowcut","size","width","gate" };
