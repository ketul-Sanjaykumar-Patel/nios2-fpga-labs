// IP_TOGGLE.v

module IP_TOGGLE (
		input  wire        Resetn,			//    Reset_Inp.reset_n
		input  wire        Clock,			//    Clock_Inp.clk
		input  wire        Cpu_ChipSel,		//             .chipselect
		input  wire [ 3:0] Cpu_Addrs,		// avalon_slave.address
		input  wire        Cpu_Read,		//             .read
		input  wire        Cpu_Write,		//             .write
		output wire [31:0] Cpu_DataRd,		//             .readdata
		input  wire [31:0] Cpu_DataWr,		//             .writedata
		output wire [ 1:0] Out_Led			//     vconduit.vled
	);

reg [31:0] 	ValueHigh;
reg [31:0] 	ValueLow;
reg [31:0] 	Compt;
reg 			VLed;

// Tempo pour une demi-seconde
localparam DEMI_SEC = 25000000;

always@(posedge Clock)
begin
	if (Resetn == 0) 
	begin
		ValueHigh <= DEMI_SEC;		VLed  <= 0;
		ValueLow  <= DEMI_SEC;		Compt <= 0;
	end 
	else
	begin
		if (Cpu_ChipSel == 1 && Cpu_Write == 1)
		begin
			if (     Cpu_Addrs == 'b0000)
			begin
				ValueHigh <= Cpu_DataWr;	ValueLow <= Cpu_DataWr;
			end
			else if (Cpu_Addrs == 'b0001)
				ValueHigh <= Cpu_DataWr;
			else if (Cpu_Addrs == 'b0010)
				ValueLow  <= Cpu_DataWr;
			else if (Cpu_Addrs == 'b0011)
			begin
				ValueHigh <= DEMI_SEC;		ValueLow <= DEMI_SEC;
			end
			VLed <= 0;	Compt <= 0;
		end
		else if (VLed == 0)
		begin
			if (Compt == ValueLow)
			begin
				VLed <= 1;	Compt <= 0;
			end
			else
				Compt <= Compt + 1;
		end
		else	// (VLed == 1)
		begin
			if (Compt == ValueHigh)
			begin
				VLed <= 0;	Compt <= 0;
			end
			else
				Compt <= Compt + 1;
		end	
	
	end
end

assign Cpu_DataRd = Compt;

assign Out_Led = {VLed, ~VLed};		// ~VLed = not VLed

endmodule
