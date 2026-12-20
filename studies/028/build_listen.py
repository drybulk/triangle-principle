"""Embed two externally computed event traces in the standalone HTML player."""
from collections import Counter
from pathlib import Path
import json
from math import sqrt

HERE = Path(__file__).resolve().parent


def build(row):
    duration = row["duration"]
    notes = sorted([s, p, round(e-s, 10), round(sqrt(v/127), 4)]
                   for s, e, p, v in row["notes"])
    tracks = [notes]
    totals = []
    for mode in ("sync", "async"):
        edges = row["runs"][mode]
        totals.append(len(edges))
        # Preserve exact onsets. Group only identical (time, destination).
        counts = Counter((s, p) for s, a, p in edges)
        tracks.append([[s, p, .16, round(sqrt(n), 4)]
                       for (s, p), n in sorted(counts.items())])
    for track in tracks:
        assert all(0 <= s <= duration and 0 <= p <= 127 and d > 0 and v > 0
                   for s, p, d, v in track)
    source = ("코랄은 4분음표를 0.5초로 두고 성부별로 이어지는 같은 음을 합쳤습니다. 변 수명은 1초입니다."
              if row["id"] == "bach" else
              "실연 MIDI에 기록된 건반을 누르고 뗀 시각과 강도를 사용했습니다. 페달은 반영하지 않았습니다. 변 수명은 0.5초입니다. A에서도 입력 시각이 일정하지 않으므로 모든 사건이 동기화되지는 않습니다.")
    return dict(name=row["title"], duration=duration, end=row["end"], tracks=tracks,
                hint=("A는 125ms 후에, B는 평균 125ms인 지수분포에서 독립적으로 뽑은 시간 후에 발화하도록 예약합니다. "
                      f"외부 입력은 {row['end']:.3f}초에 끝납니다. "
                      f"새로 저장된 추론 변은 A에서 {totals[0]:,}개, B에서 {totals[1]:,}개입니다."),
                method=source + " 두 시계 모두 XOR과 관측 우선 소모, 활동 기반 수명을 적용합니다. 종자값은 1입니다. 내부음은 외부 관측을 제외하고 새로 저장되는 추론 변의 도착 음입니다. "
                "같은 시각에 같은 음으로 도착한 변은 한 음으로 합쳐 개수의 제곱근에 비례해 진폭을 정합니다. "
                "각 내부음은 1배속에서 0.16초간 울립니다. 성부별 합성 뒤 트랙별로 큰 진폭을 부드럽게 제한합니다. "
                "점은 시작 시각이고 선은 재생 길이입니다. 화면의 시간 눈금은 사건을 묶지 않습니다.")


if __name__ == "__main__":
    data = [build(r) for r in json.loads((HERE / "audio28.json").read_text())]
    path = HERE / "listen-028.html"
    html = path.read_text()
    i = html.index('id="data" type="application/json">') + len('id="data" type="application/json">')
    j = html.index("</script>", i)
    payload = json.dumps(data, separators=(",", ":"), ensure_ascii=False).replace("<", r"\u003c")
    path.write_text(html[:i] + payload + html[j:])
