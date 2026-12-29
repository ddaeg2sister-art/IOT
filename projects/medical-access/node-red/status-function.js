let data = msg.payload;
if (typeof data === "string") {
try { data = JSON.parse(data); } catch(e) { return null; }
}
if (!data) return null;
let user = "없음", status = "대기 중";
if (data.status === "in_use") {
user = "User A"; status = "사용 중";
} else if (data.status === "locked") {
status = "사용 차단";
} else if (data.status !== "idle") return null;
return [{payload:user}, {payload:status}];
