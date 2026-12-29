import csv
for seed,tag in [(3,'M7'),(4,'M6')]:
 with open(f'../061/raw/{tag}absentConfirmON-{seed}.csv') as f:
  rows=list(csv.DictReader(f))
 w=next(i for i,r in enumerate(rows) if int(r['mask']).bit_count()>=5)
 for window,start in enumerate([0,w]):
  with open(f'field-{seed}-{window}.txt','w') as f:
   for row in rows[start:start+512]:
    print(row['mask'],row['action'],file=f)
  print(seed,window,start)
