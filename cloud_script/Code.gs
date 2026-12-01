function doGet(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getSheetByName("Sheet1");
  var uid = e.parameter.uid || "UNKNOWN";
  var item = e.parameter.item || "Unregistered Item";
  var status = e.parameter.status || "SCANNED";
  var timestamp = Utilities.formatDate(new Date(), "Asia/Kolkata", "yyyy-MM-dd HH:mm:ss");

  sheet.appendRow([timestamp, uid, item, status]);
  return ContentService.createTextOutput("Success");
}
