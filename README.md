potential extensions: 
-when a freelist node is allocated and converted into a metadata header, its next pointer field is always set to NULL. This leaves 32 bits of storage that could, in principle, be repurposed to store other useful information about the allocation, for example, by packing information at the bit level

Three issues I come accross:  split condition permit  a new header wit h0 usabel bytes, 

