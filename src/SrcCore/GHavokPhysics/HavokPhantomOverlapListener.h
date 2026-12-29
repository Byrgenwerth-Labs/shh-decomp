#ifndef HAVOKPHANTOMOVERLAPLISTENER_H
#define HAVOKPHANTOMOVERLAPLISTENER_H

struct hkpCollidableAddedEvent;
struct hkpCollidableRemovedEvent;

class hkpPhantomOverlapListener
{
public:
	virtual void collidableAddedCallback(const hkpCollidableAddedEvent& event) = 0;
	virtual void collidableRemovedCallback(const hkpCollidableRemovedEvent& event) = 0;
	virtual ~hkpPhantomOverlapListener() {}
};

#endif
