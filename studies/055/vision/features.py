"""No world access. Indexing is the same as the existing four sensory slots."""
def bits4(x):
    return tuple((x >> i) & 1 for i in range(4))

def count4(obs):
    return bits4(int(sum(obs['objects_mask'])))

def ray4(obs):
    # Count short rays across the lowest 11. Distances are scaled by 8 m.
    return bits4(int((obs['rays'][:11,0] < .25).sum()))
