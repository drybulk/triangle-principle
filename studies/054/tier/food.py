"""Evaluator-only one-step food removal on cd40bca. No target IDs enter the agent."""
import json
import math

import mujoco
import numpy as np

from madang import config as C
from madang.actions import Action
from madang.keeping import STATE_SIG
from madang.senses import sense_body, sense_hearing, sense_rays


def _empty(w, b, placed):
    """Edit only a fork. Preserve the physics/visible-state offset used by Keeping."""
    assert b.hold is None and w.edition == 2
    foods = [i for i, o in enumerate(w.scene.objects) if o.edible and i not in w.parked]
    for i in np.flatnonzero(w.nature.face.mushrooms):
        w.nature.pick(int(i))
    bread = next(i for i, o in enumerate(w.scene.objects) if o.name == 'bread0')
    pitch = max(-C.PITCH_LIMIT, b.pitch - math.radians(20))
    v = np.array([math.cos(pitch)*math.cos(b.yaw), math.cos(pitch)*math.sin(b.yaw), math.sin(pitch)])
    pos = w.eye(b) + .8 * v

    def edit():
        for i in foods:
            w._park(i)
        if placed:
            w._park(bread)
            w.parked.discard(bread)
            a = w.obj_qadr[bread]
            w.data.qpos[a:a+3] = pos
            w.regrow.pop(bread, None)
    edit()
    current = w._physics_state()
    mujoco.mj_setState(w.model, w.data, w._seen, STATE_SIG)
    edit()
    w._forward()
    mujoco.mj_setState(w.model, w.data, current, STATE_SIG)


def _eat(w, bid, act):
    return sum(e['event']=='eat' for e in w.step({bid:act}))


def _branch(world, bid, decide, intervention):
    w = world.fork()
    try:
        b = w.beings[bid]
        if intervention != 'original':
            _empty(w, b, intervention == 'placed')
        use = w.use_would(b)[0]
        bend = w.bend_and_use_would(b)[0]
        possible = ('eat', 'pick')
        exposed = not b.sleep and (use in possible or bend in possible)
        rays = sense_rays(w, b)
        body = sense_body(w, b)
        sound = sense_hearing(w, b)
        raw = decide(w, b)
        a = Action.parse(raw)
        forced = w.fork()
        try:
            eat_forced = _eat(forced, bid, {'bend':1, 'use':1})
        finally:
            forced.close()
        eat = _eat(w, bid, raw)
        info = dict(usable=int(exposed), action=json.dumps(raw, separators=(',',':'), sort_keys=True),
                    use=int(a.use), bend_use=int(a.bend and a.use), eat=eat,
                    forced_eat=eat_forced)
        return info, rays, body, sound
    finally:
        w.close()


def probe(w, b, decide, placed=False):
    """Call BEFORE acting. decide(fork, guest) must restore identical agent/RNG for each call.

    placed=False uses the original scene against removal of all available food.
    placed=True uses one existing loaf positioned on the downward ray for one
    observation against the identical empty scene. Report these separately.
    """
    assert b.hold is None and len(w.beings)==1
    mode = 'placed' if placed else 'original'
    plus, rays, body, sound = _branch(w, b.id, decide, mode)
    minus, other, body2, sound2 = _branch(w, b.id, decide, 'empty')
    assert not minus['usable'] and not minus['eat'] and not minus['forced_eat']
    assert np.array_equal(body,body2) and sound == sound2
    if not placed:
        assert np.array_equal(rays, sense_rays(w,b))
    return dict(t=w.tick, intervention=mode,
                rays_changed=int(np.any(rays!=other, axis=1).sum()),
                action_changed=int(plus['action']!=minus['action']),
                **{k+'_present':v for k,v in plus.items()},
                **{k+'_removed':v for k,v in minus.items()},
                delta_use=plus['use']-minus['use'],
                delta_bend_use=plus['bend_use']-minus['bend_use'],
                delta_eat=plus['eat']-minus['eat'])
