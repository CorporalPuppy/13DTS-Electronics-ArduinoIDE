const char PAGE_MAIN[] PROGMEM = R"=====(

<!DOCTYPE html>
<html lang="en" class="js-focus-visible">

<head>
  <title>Web Page Update Demo</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
</head>


  <style>
  	.center {
      display: flex;
      justify-content: center;
      align-items: center;
    }
    table {
      position: relative;
      width:100%;
      border-spacing: 0px;
    }
    tr {
   
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
      
    }
    th {
      height: 20px;
      padding: 3px 15px;
      background-color: #343a40;
      color: #FFFFFF !important;
 
      }
    td {
      height: 20px;
       padding: 3px 15px;
 
    }
    .tabledata {
      font-size: 24px;
      position: relative;
      padding-left: 5px;
      padding-top: 5px;
      height:   25px;
      border-radius: 5px;
      color: #FFFFFF;
      line-height: 20px;
      transition: all 200ms ease-in-out;
      background-color: #00AA00;
   
    }
    .fanrpmslider {
      width: 30%;
      height: 55px;
      outline: none;
      height: 25px;
    }
    .bodytext {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 24px;
      text-align: left;
      font-weight: light;
      border-radius: 5px;
      display:inline;
    }
    .navbar {
      width: 100%;
      height: 50px;
      margin: 0;
      padding: 10px 0px;
      background-color: #FFF;
      color: #000000;
      border-bottom: 5px solid #293578;
    }
    .fixed-top {
      position: fixed;
      top: 0;
      right: 0;
      left: 0;
      z-index: 1030;
    }
    .navtitle {
      float: left;
      height: 50px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 50px;
      font-weight: bold;
      line-height: 50px;
      padding-left: 20px;
    }
   .navheading {
     position: fixed;
     left: 60%;
     height: 50px;
     font-family: "Verdana", "Arial", sans-serif;
     font-size: 20px;
     font-weight: bold;
     line-height: 20px;
     padding-right: 20px;
   }
   .navdata {
      justify-content: flex-end;
      position: fixed;
      left: 70%;
      height: 50px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
      font-weight: bold;
      line-height: 20px;
      padding-right: 20px;
   }
    .category {
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: bold;
      font-size: 32px;
      line-height: 50px;
      padding: 20px 10px 0px 10px;
      color: #000000;
    }
    .heading {
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: normal;
      font-size: 28px;
      text-align: left;
    }
  
    .btn {
      width: 100%;
      height: 70px;
      background-color: #444444;
      border: none;
      color: white;
      padding: 10px;
      text-align: center;
      text-decoration: none;
      display: block;
      font-size: 28px;
      margin: 0;
      cursor: pointer;
      box-sizing: border-box;
      border-radius: 5px;
    }
    .foot {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
      position: relative;
      height:   30px;
      text-align: center;   
      color: #AAAAAA;
      line-height: 20px;
    }
    .container {
      width: 100%;
      max-width: none;
      margin: 0;
      padding: 0 10px;
      box-sizing: border-box;
    }
    table tr:first-child th:first-child {
      border-top-left-radius: 5px;
    }
    table tr:first-child th:last-child {
      border-top-right-radius: 5px;
    }
    table tr:last-child td:first-child {
      border-bottom-left-radius: 5px;
    }
    table tr:last-child td:last-child {
      border-bottom-right-radius: 5px;
    }
    

    #numpadTable {
      width: 100%;
      max-width: 900px;
      table-layout: fixed;
      margin: 0 auto;
    }

    #numpadTable td {
      width: 25%;
      padding: 4px;
    }

  </style>

  <body style="background-color: #efefef" onload="process()">
  
    <header>
      <div class="navbar fixed-top">
          <div class="container">
            <div class="navtitle">Door Toggler Dashboard</div>
            <div class="navdata" id = "date">mm/dd/yyyy</div>
            <div class="navheading">DATE</div><br>
            <div class="navdata" id = "time">00:00:00</div>
            <div class="navheading">TIME</div>
            
          </div>
      </div>
    </header>
  
    <main class="container" style="margin-top:70px">
      <div style="border-radius: 10px !important;" class="center">
        <table style="width: 100%;" class='center'>
          <colgroup>
            <col span="1" style="background-color:rgb(230,230,230); width: 20%; color:#000000 ;">
            <col span="1" style="background-color:rgb(200,200,200); width: 15%; color:#000000 ;">
            <col span="1" style="background-color:rgb(180,180,180); width: 15%; color:#000000 ;">
          </colgroup>
          <col span="2"style="background-color:rgb(0,0,0); color:#FFFFFF">
        <col span="2"style="background-color:rgb(0,0,0); color:#FFFFFF">
        <col span="2"style="background-color:rgb(0,0,0); color:#FFFFFF">

        <tr>
          <th colspan="1"><div class="heading">Name</div></th>
          <th colspan="1"><div class="heading">State</div></th>
        </tr>
        <tr>
          <td><div class="bodytext">Door State</div></td>
          <td><div class="tabledata" id = "doorState"></div></td>
        </tr>
        </table>
      </div>

      <div class="category center">Numberpad Monitor</div>
      <div style="border-radius: 10px !important;" class="center">
        <table style="width: 100%;">
            <tr>
              <td><div class="tabledata" id="char0"></div></td>
              <td><div class="tabledata" id="char1"></div></td>
              <td><div class="tabledata" id="char2"></div></td>
              <td><div class="tabledata" id="char3"></div></td>
            </tr>
        </table>
      </div>

      <div class="category center">Numberpad Keys</div>
      <div class="center">
      	<table id="numpadTable"></table>
      </div>
    </main>

    <footer div class="foot" id = "temp" >&#169; 2026 - Elijah Misa - 13DTS - Electronics Demo Website</div></footer>
  
  </body>


  <script type = "text/javascript">
  
    // global variable visible to all java functions
    var xmlHttp=createXmlHttpObject();

    // initlizae buttons
    // credit: https://stackoverflow.com/questions/32848002/how-to-use-javascript-for-loop-to-create-buttons 
    document.addEventListener("DOMContentLoaded", function(event){ 
    var buttonsWanted = 16;
    var doc = document;
    var docFrag = document.createDocumentFragment();

    let charKeys = [ // using https://www.freecodecamp.org/news/javascript-2d-arrays/ 
      ['1','2','3','A'],
      ['4','5','6','B'],
      ['7','8','9','C'],
      ['*','0','#','D']
    ];

    let rows=4;
    let cols=4;

    for(var x=0; x<rows; x++){
    	var tableRow = doc.createElement('tr');
      tableRow.setAttribute('class', 'center');
      for(var y=0; y<cols; y++){
        var button = doc.createElement('button');
        button.setAttribute('type', 'button');
        button.setAttribute('class', 'btn');
        button.setAttribute('id', 'btn');
        // f strings equivalent in here: https://www.geeksforgeeks.org/python/javascript-equivalent-of-python-f-string/ 

        const functionParamString = "buttonPress('"+x+","+y+"')";
        button.setAttribute('onclick', functionParamString); // double checked with https://www.geeksforgeeks.org/javascript/javascript-pass-string-parameter-in-onclick-function/ 
        button.innerHTML=charKeys[x][y];

        tableRow.appendChild(button);
      }
        
        docFrag.appendChild(tableRow);
    }
    
    doc.getElementById('numpadTable').appendChild(docFrag);});
    

    // function to create XML object
    function createXmlHttpObject(){
      if(window.XMLHttpRequest){
        xmlHttp=new XMLHttpRequest();
      }
      else{
        xmlHttp=new ActiveXObject("Microsoft.XMLHTTP");
      }
      return xmlHttp;
    }

    // function to handle the response from the ESP
    function response(){
      var char0;
      var char1;
      var char2;
      var char3;
      
      var dt = new Date();
      var xmlResponse;
      var xmldoc;
    
      // get the xml stream
      if(this.responseXML != null){

        // date and specifics
        xmlResponse=xmlHttp.responseXML;
        document.getElementById("time").innerHTML = dt.toLocaleTimeString();
        document.getElementById("date").innerHTML = dt.toLocaleDateString();

        // Numpad Readings
        xmldoc = xmlResponse.getElementsByTagName("C0");
        message = xmldoc[0].firstChild.nodeValue;
        document.getElementById("char0").innerHTML=message;

        xmldoc = xmlResponse.getElementsByTagName("C1");
        message = xmldoc[0].firstChild.nodeValue;
        document.getElementById("char1").innerHTML=message;

        xmldoc = xmlResponse.getElementsByTagName("C2");
        message = xmldoc[0].firstChild.nodeValue;
        document.getElementById("char2").innerHTML=message;

        xmldoc = xmlResponse.getElementsByTagName("C3");
        message = xmldoc[0].firstChild.nodeValue;
        document.getElementById("char3").innerHTML=message;

        // Door State
        xmldoc = xmlResponse.getElementsByTagName("DS");
        message = xmldoc[0].firstChild.nodeValue;
        if (message=='1'){
          document.getElementById("doorState").style.backgroundColor='#FF0000';
          document.getElementById("doorState").innerHTML='Locked';
        } else {
          document.getElementById("doorState").style.backgroundColor='#008000';
          document.getElementById("doorState").innerHTML='Unlocked';
        }
        
      }
     }
  
    // general processing code for the web page to ask for an XML steam
    // this is actually why you need to keep sending data to the page to 
    // force this call with stuff like this
    // server.on("/xml", SendXML);
    // otherwise the page will not request XML from the ESP, and updates will not happen
    function process(){
     
     if(xmlHttp.readyState==0 || xmlHttp.readyState==4) {
        xmlHttp.open("PUT","xml",true);
        xmlHttp.onreadystatechange=response;
        xmlHttp.send(null);
      }       
        // you may have to play with this value, big pages need more porcessing time, and hence
        // a longer timeout
        setTimeout("process()",100);
    }
    
    // handle numpad inputs through html
    function buttonPress(charIndex){
      var xhttp = new XMLHttpRequest();
      var message;
      xhttp.open("PUT", "/BUTTONPRESS?VALUE="+charIndex, true);
      xhttp.send();
    }
  
  </script>

</html>


)=====";