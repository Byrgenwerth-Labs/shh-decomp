#ifndef HAVOKCOLLISIONPROCESSOR_H
#define HAVOKCOLLISIONPROCESSOR_H

struct hkpContactPointAddedEvent;
struct hkpContactPointConfirmedEvent;
struct hkpContactPointRemovedEvent;
struct hkpContactProcessEvent;

class hkpCollisionListener
{
public:
	virtual void contactPointAddedCallback(hkpContactPointAddedEvent& event) = 0;
	virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent& event) = 0;
	virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent& event) = 0;
	virtual void contactProcessCallback(hkpContactProcessEvent& event);
	virtual ~hkpCollisionListener();
};

namespace physics
{
struct TWorld;

struct TGlobalCollisionListener : public hkpCollisionListener
{
	TGlobalCollisionListener(TWorld* world);
#ifndef _XBOX
	virtual ~TGlobalCollisionListener();
#endif
	virtual void contactPointAddedCallback(hkpContactPointAddedEvent& event);
	virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent& event);
	virtual void contactProcessCallback(hkpContactProcessEvent& event);
	virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent& event);

#ifndef _XBOX
private:
	// The PC listener unregisters from its owning world on destruction.
	TWorld* m_world;
#endif
};

struct TRagdollCollisionListener : public TGlobalCollisionListener
{
	virtual void contactPointAddedCallback(hkpContactPointAddedEvent& event);
	static TRagdollCollisionListener* Instance(TWorld* world);

private:
	static TRagdollCollisionListener* ms_pInstance;
	TRagdollCollisionListener(TWorld* world) : TGlobalCollisionListener(world) {}
};
}

inline hkpCollisionListener::~hkpCollisionListener() {}

#endif
