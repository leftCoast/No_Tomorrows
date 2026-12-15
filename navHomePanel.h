#ifndef navHomePanel_h
#define navHomePanel_h


#include <lilOS.h>
#include <dispTools.h>
#include <runningAvg.h>
#include <debug.h>

// *****************************************************
//                      navHomePanel
// *****************************************************


class navHomePanel : public homePanel {

	public:
				navHomePanel(void);
	virtual	~navHomePanel(void);

	virtual	void	setup(void);
	virtual	void	drawSelf(void);
				//void	setDotLoc(void);
	virtual	void	loop(void);

				/*
				timeObj*	anchorTimer;
				rectObj*	locDot;
				mapper*	distMapper;
				point		centerPt;
				point		ourLoc;
				runningAvg*	xAvg;	
				runningAvg*	yAvg;
				*/	
};

#endif
