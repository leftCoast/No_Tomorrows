#include <twoDMath.h>
#include <rectArrange.h>
#include <navigation.h>
#include <navOS.h>
#include <navHomePanel.h>
#include <markList.h>
#include <navPrefs.h>
#include <anchWtch.h>


//#include <debug.h>

#define APP_ICON_H	40
#define APP_ICON_Y	4

#define DATE_TIME_X				10
#define DATE_TIME_Y				2
#define FIX_X						270
#define FIX_Y						2
			
#define SPEED_RECT				50,43,250,64	//30,33,250,64	//10,30,250,64
#define DEPTH_RECT				50,107,250,64	//30,103,250,64	//10,105,250,64
#define BEARING_RECT				50,171,250,64	//30,173,250,64	//10,180,250,64
#define DISTANCE_RECT			50,235,250,64	//30,243,250,64	//10,255,250,64
#define COG_RECT					50,299,250,64	//30,313,250,64	//10,330,250,64

#define LAT_LON_X					60
#define LAT_LON_Y					375	

#define ANCHOR_WATCH_MS			100


// *****************************************************
//                      navHomePanel
// *****************************************************


navHomePanel::navHomePanel(void)
	: homePanel() {
	
	ourOS.setScr(false);
	anchorTimer = new timeObj(ANCHOR_WATCH_MS);
}


navHomePanel::~navHomePanel(void) {  }


void navHomePanel::setup(void) {

	rect			iconBar;
	rect			aRect;
	iconArrange	spreader;
	int			defX;
	int			defY;
	
	fixLED* fixLight = new fixLED(FIX_X,FIX_Y);
	if (fixLight) {
		fixLight->setColors(&green,&red);
		addObj(fixLight);
	}
	
	GPSDateTime* clock = new GPSDateTime(DATE_TIME_X,DATE_TIME_Y);
	if (clock) {
		addObj(clock);
	}
	
	GPSLatLon* latLonReadout = new GPSLatLon(LAT_LON_X,LAT_LON_Y);
	if (latLonReadout) {
		addObj(latLonReadout);
	}
	
	if (ourNavigator->anchored()) {
		aRect.setRect(10,30,300,300);															
		circleObj*	theRing = new circleObj(&aRect,&white);
		if (theRing) {
			centerPt = aRect.getCenter();
			ourLoc = aRect.getCenter();
			addObj(theRing);
		}
		aRect.insetRect(145);
		circleObj*	theCenter = new circleObj(&aRect,&white);
		if (theCenter) {
			addObj(theCenter);
		}
		
		aRect.insetRect(1);
		locDot = new circleObj(&aRect,&green);
		distMapper = new mapper(0,ourNavigator->getRadius(),0,150);
		if (locDot && distMapper) {
			setDotLoc();
			addObj(locDot);
		}
		
		delay(5);
		
	} else {
		speedBox* knotGauge = new speedBox(SPEED_RECT,"Kn","Speed",1);
		if (knotGauge) {
			knotGauge->setHandler(ourNavigator->knotMeter);
			addObj(knotGauge);
		}
		
		depthBox* depthGauge = new depthBox(DEPTH_RECT,"Fm","Depth",1);
		if (depthGauge) {
			depthGauge->setHandler(ourNavigator->depthSounder);
			addObj(depthGauge);
		}
		
		bearingBox* bearingGauge = new bearingBox(BEARING_RECT,"Deg m","Bearing",0);
		if (bearingGauge) {
			addObj(bearingGauge);
		}
		
		distanceBox* distanceGauge = new distanceBox(DISTANCE_RECT,"N mi","Distance",2);
		if (distanceGauge) {
			addObj(distanceGauge);
		}
		
		COGBox* COGGauge = new COGBox(COG_RECT,"Deg m","COG",0);
		if (COGGauge) {
			addObj(COGGauge);
		}
	}
	
	
	// Setting up the spreader for the icon list across the bottom of the display.
	
	iconBar.x = 0;											// Set at the left edge.
	iconBar.y = screen->height() - APP_ICON_H;	// Set to display bottom - height of icon.
	iconBar.width = screen->width();					// Set to width of the display.
	iconBar.height = APP_ICON_H;						// Set to height of icon.
	spreader.settings(&iconBar,10,20);				// Setup the spreader's limits.
	
	defX = 0;	// It no longer really matters where we initially put the icons.
	defY = 0;	// The spreader will arrange them for us.
	
	appIcon*  markEditer = new appIcon(defX++, defY++, markListApp, iconPath(markListApp));
	addObj(markEditer);
	spreader.addRect(markEditer);
	
	appIcon* prefs  = new appIcon(defX++, defY++, navPrefsApp, iconPath(navPrefsApp));
	addObj(prefs);
	spreader.addRect(prefs);
	
	appIcon*  engMOn = new appIcon(defX++, defY++, engMonApp, iconPath(engMonApp));
	addObj(engMOn);
	spreader.addRect(engMOn);
	
	appIcon*  anchorWatch = new appIcon(defX++, defY++, anchorWatchApp, iconPath(anchorWatchApp));
	addObj(anchorWatch);
	spreader.addRect(anchorWatch);
	
	appIcon*  calc = new appIcon(defX++, defY++, calcApp, iconPath(calcApp));
	addObj(calc);
	spreader.addRect(calc);
}


void navHomePanel::drawSelf(void) {

	screen->fillScreen(&black);
	ourOS.setScr(true);
}

/*
void  navHomePanel::setDotLoc(void) {

	double	distance;
	double	angle;
	double	radians;
	point		newLoc;
	twoDPt	vector;
	
	if (ourNavigator->haveFix()) {
		distance = ourNavigator->distFromAnchor();	// Grab distance in feet.
		distance = distMapper->map(distance);			// Convert distance to pixels.
		angle = ourNavigator->courseFromAnchor();		// Grab angle in degrees North being zero.
		angle = angle + 90;									// Math version with zeop being east.
		radians = degToRad(angle);							// Math wants radians.
		vector.setPtPolar(distance,radians);			// Set it in as a vector.
		newLoc.x = round(vector.getX());					// This shoule be the x locaton of our boat.
		newLoc.y = round(vector.getY());					// And the y location.
		newLoc.x = newLoc.x + centerPt.x;				// Move it to the circle.
		newLoc.y = newLoc.y + centerPt.y;				//
		locDot->centerRect(&newLoc);						// Move the boat.
	}
}
*/
	
void  navHomePanel::setDotLoc(void) {

	double	distance;
	double	angle;
	double	radians;
	point		newLoc;
	twoDPt	vector;
	
	if (ourNavigator->haveFix()) {
		distance = ourNavigator->distFromAnchor();	// Grab distance in feet.
		Serial.println(distance);
		angle = ourNavigator->courseFromAnchor();		// Grab angle in degrees North being zero.
		Serial.println(angle);
		Serial.println("---");
		angle = angle + 90;									// Math version with zeop being east.
		radians = degToRad(angle);							// Math wants radians.
		vector.setPtPolar(distance,radians);			// Set it in as a vector.
		newLoc.x = round(distMapper->map(vector.getX()));
		newLoc.y = round(distMapper->map(vector.getY()));
		newLoc.x = newLoc.x + centerPt.x;				// Move it to the circle.
		newLoc.y = newLoc.y + centerPt.y;				//
		locDot->centerRect(&newLoc);						// Move the boat.
		locDot->setNeedRefresh();
	}
}	

		
void navHomePanel::loop(void) {

	if (ourNavigator->anchored()) {
		if (anchorTimer->ding()) {
			setDotLoc();
			anchorTimer->start();
		}
	}
}









	


